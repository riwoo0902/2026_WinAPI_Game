#include "pch.h"
#include "SlimePop.h"
#include "Animator.h"
#include "SceneManager.h"
#include "HitParticle.h"

// 커지는 시간과, 얼마나 더 커지는지 (0.45면 1.45배까지)
constexpr float POP_TIME = 0.12f;
constexpr float POP_SCALE = 0.45f;
// 슬라임과 같은 배율로 그린다
constexpr float SIZE_SCALE = 2.f;
// 슬라임 시트의 한 칸 크기와, 흰색 그림이 있는 묶음 번호 (색 3개 x 밝기 5단계 다음인 맨 마지막 묶음)
constexpr int FRAME_SIZE = 16;
constexpr int WHITE_INDEX = 15;

SlimePop::SlimePop()
{
	m_animator = AddComponent<Animator>();
}

void SlimePop::Play(int color, bool flipX)
{
	m_color = color;

	// 흰색 묶음의 Idle 줄 첫 칸 한 장만 보여 준다 (한 묶음이 두 줄이라 * 2)
	Animation* white = m_animator->AddAnimation(L"White", L"Slime",
		{ 0, FRAME_SIZE * 2 * WHITE_INDEX }, { FRAME_SIZE, FRAME_SIZE }, { FRAME_SIZE, 0 },
		1, POP_TIME);
	if (white == nullptr)
	{
		Destroy();
		return;
	}
	m_animator->Play(L"White");
	m_animator->SetFlipX(flipX);   // 죽은 슬라임이 보던 방향 그대로

	m_baseSize = m_animator->GetFrameSize() * SIZE_SCALE;
	m_startPos = GetPos();
	SetSize(m_baseSize);
}

void SlimePop::Update()
{
	m_timer += fDT;
	if (m_timer >= POP_TIME)
	{
		// 다 커졌으면 그 자리에서 파티클을 터뜨리고 사라진다
		constexpr float PARTICLE_SCALE = 1.f;
		HitParticle* particle = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<HitParticle>(Layer::Effect);
		particle->SetPos(m_startPos);
		particle->Play(m_color, PARTICLE_SCALE);

		Destroy();
		return;
	}

	// rate는 0에서 1로 간다. 시간이 갈수록 점점 커진다
	float rate = m_timer / POP_TIME;
	Vec2 size = m_baseSize * (1.f + POP_SCALE * rate);
	SetSize(size);

	// 가운데를 기준으로 커지면 발이 땅을 파고들어서, 커진 높이의 절반만큼 위로 올려 발밑을 고정한다
	SetPos(m_startPos - Vec2(0.f, (size.y - m_baseSize.y) / 2.f));
}
