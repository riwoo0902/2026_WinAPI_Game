#include "pch.h"
#include "Slime.h"
#include "Animator.h"
#include "BoxCollider.h"
#include "Health.h"
#include "EnemyManager.h"
#include "CurrencyManager.h"
#include "Slow.h"
#include "BattleArea.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "SceneManager.h"
#include "HitParticle.h"

constexpr float SIZE_SCALE = 2.f;
constexpr float REST_TIME = 0.6f;

// ��Ʈ�� �� ���� �� ���� (���� Idle, �Ʒ��� Hop)
// �� ������ ���, �Ķ�, �����̰� ������ ���� �ͺ��� ��ο� �ͱ��� 5�ܰ�
// �� ������ ������ �¾��� �� ���� ���
constexpr int COLOR_COUNT = 3;
constexpr int SHADE_COUNT = 5;
constexpr int FRAME_SIZE = 16;
constexpr int FRAME_COUNT = 8;
// Hop �ٿ��� ���� ������ �׸� (������ �� ����)
const int LAND_FRAME = 5;
const float LAND_TIME = 0.1f;

Slime::Slime()
{
	m_animator = AddComponent<Animator>();

	m_color = GetRandomColor();
	int idleY = FRAME_SIZE * 2 * (m_color * SHADE_COUNT);
	int hopY = idleY + FRAME_SIZE;

	m_idle = m_animator->AddAnimation(L"Idle", L"Slime",
		{ 0, idleY }, { FRAME_SIZE, FRAME_SIZE }, { FRAME_SIZE, 0 }, FRAME_COUNT, 0.12f);
	m_hop = m_animator->AddAnimation(L"Hop", L"Slime",
		{ 0, hopY }, { FRAME_SIZE, FRAME_SIZE }, { FRAME_SIZE, 0 }, FRAME_COUNT, 0.08f, false);
	if (m_hop != nullptr)
	{
		// 2 ~ 4�� �׸��� ���߿� �� �׸��̶� �׵��ȸ� ������ ����
		constexpr int JUMP_START = 2;
		constexpr int JUMP_END = 5;
		m_hop->AddFrameEvent(JUMP_START, [this]() { m_isJumping = true; });
		m_hop->AddFrameEvent(JUMP_END, [this]() { m_isJumping = false; });
		m_hop->SetEndEvent([this]()
			{
				m_isHopping = false;
				m_isJumping = false;
				m_animator->Play(L"Idle");
			});
	}
	m_land = AddHopFrame(m_animator, L"Land", m_color, LAND_FRAME);
	m_animator->Play(L"Idle");
	SetSize(m_animator->GetFrameSize() * SIZE_SCALE);

	m_shadowTex = GET_SINGLE(ResourceManager)->GetTexture(L"SlimeShadow");

	AddComponent<BoxCollider>();

	m_health = AddComponent<Health>(5);
	m_health->SetDeadEvent([this]() { OnDead(); });
	m_health->SetHitEvent([this]() { OnHit(); });

	GET_SINGLE(EnemyManager)->Register(this);
	SetTarget();

	// �� ���� �� ���ڷ� ���� �ʰ� ó�� ���� �ð��� �ٸ���
	m_timer = REST_TIME * (rand() % 100) / 100.f;
}

Slime::~Slime()
{
	GET_SINGLE(EnemyManager)->Unregister(this);
}

void Slime::Update()
{
	constexpr float JUMP_SPEED = 100.f;

	if (m_flashTimer > 0.f)
	{
		m_flashTimer -= fDT;
		if (m_flashTimer <= 0.f)
			SetFlash(false);
	}

	if (m_landTimer > 0.f)
	{
		// ���� ���Ŀ��� ������ �׸����� ��� ���� �ִ´�
		m_landTimer -= fDT;
		if (m_landTimer <= 0.f)
			m_animator->Play(L"Idle");
		return;
	}

	if (!m_isHopping)
	{
		m_timer += fDT;
		if (m_timer >= REST_TIME)
			Hop();
		return;
	}

	if (!m_isJumping)
		return;

	Vec2 delta = m_dir * JUMP_SPEED * fDT;
	bool blocked = BattleArea::IsBlocked(GetPos() + delta);

	if (m_isEntering)
	{
		// ȭ�� ���� ���� ���� ���̶�, ������ �߿��� �˻����� �ʰ� �׳� ����
		// �ٴ� �� �ִ� ���� ó�� ������ �׶����ʹ� ���ó�� �˻��Ѵ�
		if (!blocked)
			m_isEntering = false;
	}
	else if (blocked)
	{
		// ������ ���� ������ �����̸� ���߰� �ٸ� �������� �ٽ� ������
		m_isJumping = false;
		SetTarget();
		return;
	}

	float speed = SPEED;
	Slow* slow = GetComponent<Slow>();
	if (slow != nullptr)
		speed *= slow->GetSpeedRate();

	Translate(dir.Normalized() * speed * fDT);
	m_animator->SetFlipX(dir.x < 0.f);
}

void Slime::Render(HDC hdc)
{
	// �׸��ڴ� �߹ؿ� ���� (������ �׸��� Animator�� �� ���� �׸���)
	constexpr float SHADOW_OFFSET = 6.f;
	constexpr BYTE SHADOW_ALPHA = 80;

	if (m_shadowTex == nullptr)
		return;

	Vec2 pos = GetPos() + Vec2(0.f, SHADOW_OFFSET * SIZE_SCALE);
	Vec2 size = Vec2(m_shadowTex->GetWidth(), m_shadowTex->GetHeight()) * SIZE_SCALE;
	Utils::DrawTextureAlpha(hdc, m_shadowTex, pos, size, SHADOW_ALPHA);
}

void Slime::Hop()
{
	constexpr float ARRIVE_DISTANCE = 30.f;

	Vec2 dir = m_target - GetPos();
	if (dir.Length() < ARRIVE_DISTANCE)
	{
		SetTarget();
		dir = m_target - GetPos();
	}

	m_dir = dir.Normalized();
	m_animator->SetFlipX(m_dir.x < 0.f);

	m_timer = 0.f;
	m_isHopping = true;
	m_animator->Play(L"Hop");
}

void Slime::OnHit()
{
	constexpr float FLASH_TIME = 0.1f;
	m_flashTimer = FLASH_TIME;
	SetFlash(true);

	// �±⸸ ���� ���� �۰�, �̹� �������� ���� ���� ���� ũ��� ������
	constexpr float HIT_SCALE = 0.75f;
	constexpr float DEAD_SCALE = 1.f;
	float scale = m_health->IsDead() ? DEAD_SCALE : HIT_SCALE;

	HitParticle* particle = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<HitParticle>(Layer::Effect);
	particle->SetPos(GetPos());
	particle->Play(m_color, scale);
}

void Slime::OnDead()
{
	// Ÿ��Ʋ ȭ��ó�� ���� �ֱ⸸ �ϴ� �������� ������ ���� �ʴ´�
	if (!m_giveReward)
		return;

	GET_SINGLE(CurrencyManager)->Add(CurrencyType::Gold, 10);
	GET_SINGLE(EnemyManager)->AddKill();
}

void Slime::EnterFrom(Vec2 startPos)
{
	SetPos(startPos);
	m_isEntering = true;
}

void Slime::SetColor(int color)
{
	m_color = color;
	SetFlash(false);   // �ٲ� ���� ���� �е��� �ִϸ��̼��� �ٽ� �����
}

void Slime::SetMaxHp(long long maxHp)
{
	m_health->SetMaxHp(maxHp);
}

void Slime::Land()
{
	m_landTimer = LAND_TIME;
	m_animator->Play(L"Land");
}

Animation* Slime::AddHopFrame(Animator* animator, const wstring& name, int color, int frame)
{
	// �� ���� ���� ���� �������� Hop ��(�Ʒ���)�� frame��° ĭ
	int hopY = FRAME_SIZE * 2 * (color * SHADE_COUNT) + FRAME_SIZE;
	return animator->AddAnimation(name, L"Slime",
		{ FRAME_SIZE * frame, hopY }, { FRAME_SIZE, FRAME_SIZE }, { FRAME_SIZE, 0 }, 1, 0.1f);
}

int Slime::GetRandomColor()
{
	return rand() % COLOR_COUNT;
}

void Slime::SetFlash(bool flash)
{
	if (m_idle == nullptr || m_hop == nullptr)
		return;

	// �� ��° ������ �������� �ٲ� �ش� (����� �� ������ ����)
	int index = flash ? COLOR_COUNT * SHADE_COUNT : m_color * SHADE_COUNT + GetShade();
	int idleY = FRAME_SIZE * 2 * index;
	m_idle->SetLeftTop({ 0, idleY });
	m_hop->SetLeftTop({ 0, idleY + FRAME_SIZE });
	if (m_land != nullptr)
		m_land->SetLeftTop({ FRAME_SIZE * LAND_FRAME, idleY + FRAME_SIZE });
}

int Slime::GetShade() const
{
	// ���� ü�¸�ŭ ��ο� �ܰ�� (ü���� �����̸� 0, ���� ������ 4)
	long long maxHp = m_health->GetMaxHp();
	long long lost = maxHp - m_health->GetHp();
	int shade = (int)(lost * SHADE_COUNT / maxHp);
	return std::min(shade, SHADE_COUNT - 1);
}

void Slime::SetTarget()
{
	m_target = BattleArea::GetRandomPos();
}
