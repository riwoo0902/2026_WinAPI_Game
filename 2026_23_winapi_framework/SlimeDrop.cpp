#include "pch.h"
#include "SlimeDrop.h"
#include "Slime.h"
#include "Animator.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "SceneManager.h"

// 떨어지는 속도가 1초에 얼마나 빨라지는지
const float GRAVITY = 1200.f;
// Hop 줄에서 길쭉한 그림 (떨어지는 동안 쓴다)
const int FALL_FRAME = 2;
// 슬라임 그림과 같은 배율
const float SIZE_SCALE = 2.f;
// 그림자 위치와 진하기는 슬라임과 같게, 크기는 멀 때 이 비율에서 시작해 점점 커진다
const float SHADOW_OFFSET = 6.f;
const BYTE SHADOW_ALPHA = 80;
const float SHADOW_MIN_SCALE = 0.3f;
// 타이틀에서는 한 대에 죽게 한다
const long long TITLE_SLIME_HP = 1;

int SlimeDrop::s_count = 0;

SlimeDrop::SlimeDrop()
{
	++s_count;

	m_color = Slime::GetRandomColor();
	m_shadowTex = GET_SINGLE(ResourceManager)->GetTexture(L"SlimeShadow");

	m_animator = AddComponent<Animator>();
	Slime::AddHopFrame(m_animator, L"Fall", m_color, FALL_FRAME);
	m_animator->Play(L"Fall");
	SetSize(m_animator->GetFrameSize() * SIZE_SCALE);
}

SlimeDrop::~SlimeDrop()
{
	--s_count;
}

void SlimeDrop::Drop(Vec2 landPos, float startY)
{
	m_landPos = landPos;
	m_startY = startY;
	m_speed = 0.f;
	SetPos({ landPos.x, startY });
}

void SlimeDrop::Update()
{
	// 속도가 계속 붙어서 점점 빨리 떨어진다
	m_speed += GRAVITY * fDT;
	Translate({ 0.f, m_speed * fDT });

	if (GetPos().y >= m_landPos.y)
		Land();
}

void SlimeDrop::Render(HDC hdc)
{
	// 착지할 자리에 그림자를 미리 그린다. 땅에 가까워질수록 크게
	float progress = (GetPos().y - m_startY) / (m_landPos.y - m_startY);
	progress = std::clamp(progress, 0.f, 1.f);
	float scale = SHADOW_MIN_SCALE + (1.f - SHADOW_MIN_SCALE) * progress;

	if (m_shadowTex == nullptr)
		return;

	Vec2 pos = m_landPos + Vec2(0.f, SHADOW_OFFSET * SIZE_SCALE);
	Vec2 size = Vec2(m_shadowTex->GetWidth(), m_shadowTex->GetHeight()) * SIZE_SCALE * scale;
	Utils::DrawTextureAlpha(hdc, m_shadowTex, pos, size, SHADOW_ALPHA);
}

void SlimeDrop::Land()
{
	// 같은 색의 진짜 슬라임을 착지한 자리에 만들고 자신은 사라진다
	Slime* slime = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<Slime>(Layer::Enemy);
	slime->SetPos(m_landPos);
	slime->SetColor(m_color);
	slime->SetReward(false);
	slime->SetMaxHp(TITLE_SLIME_HP);
	slime->Land();

	Destroy();
}
