#include "pch.h"
#include "AttackRange.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "StatManager.h"
#include "WeaponManager.h"
#include "Animator.h"

// �׸�(32ĭ) �ȿ��� ���� 28ĭ�� �����ؼ�, �� �ٱ����� ���� ������ �µ��� Ű��� ����
constexpr float RING_SCALE = 32.f / 28.f;
// ������ �� ���� ��� Ŀ���� ���ƿ��� �ð��� Ŀ���� ����
constexpr float PULSE_TIME = 0.05f;
constexpr float PULSE_SCALE = 0.1f;

AttackRange::AttackRange()
{
	m_fillTex = GET_SINGLE(ResourceManager)->GetTexture(L"AttackCircleFill");

	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"AttackCircle",
		{ 0,0 }, { 32,32 }, { 32,0 }, 8, 0.08f);
	m_animator->Play(L"Idle");
	m_baseSize = m_animator->GetFrameSize();
	SetSize(m_baseSize);
}

void AttackRange::Update()
{
	SetPos(GET_MOUSEPOS / (float)SCALE);

	GET_SINGLE(WeaponManager)->Update();

	if (GET_KEYDOWN(Key::LBUTTON))
	{
		StartPulse();
		GET_SINGLE(WeaponManager)->
			TryAttack(Input::GetMousePos());
	}

	UpdateSize();
}

void AttackRange::StartPulse()
{
	m_pulseTimer = PULSE_TIME;
}

void AttackRange::UpdateSize()
{
	//float range = GET_SINGLE(StatManager)->Get(StatType::Range);
	float weaponRadius = GET_SINGLE(WeaponManager)->GetCurWeapon()->radius;
	m_baseSize = { weaponRadius * 2, weaponRadius * 2 };

	if (m_pulseTimer > 0.f)
		m_pulseTimer = std::max(0.f, m_pulseTimer - fDT);

	float rate = 1.f - m_pulseTimer / PULSE_TIME;
	SetSize(m_baseSize * RING_SCALE * (1.f + PULSE_SCALE * std::sin(rate * PI)));
}

void AttackRange::Render(HDC hdc)
{
	// �� ������ ���� ä��� (���� ���� �׵θ��� Animator�� �� ���� �׸���)
	constexpr BYTE FILL_ALPHA = 38;
	Utils::DrawTextureAlpha(hdc, m_fillTex, GetPos(), GetSize(), FILL_ALPHA);
}

void AttackRange::Attack()
{
	/*auto* stat = GET_SINGLE(StatManager);
	m_damageSystem.SetCenter(GetPos());
	m_damageSystem.SetRadius(stat->Get(StatType::Range));
	m_damageSystem.Attack((long long)stat->Get(StatType::Damage));*/
}
