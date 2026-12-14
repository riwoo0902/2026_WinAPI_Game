#include "pch.h"
#include "HitParticle.h"
#include "Animator.h"

HitParticle::HitParticle()
{
	m_animator = AddComponent<Animator>();
}

void HitParticle::Play(int color, float scale)
{
	// 시트는 색마다 네 줄 (슬라임 시트와 같은 순서: 노랑, 파랑, 빨강)
	// 같은 색 안의 네 줄은 터지는 모양이 서로 달라서, 그중 하나를 무작위로 고른다
	constexpr int VARIANT_COUNT = 4;
	int row = color * VARIANT_COUNT + rand() % VARIANT_COUNT;

	constexpr int FRAME_SIZE = 96;
	constexpr int FRAME_COUNT = 27;
	constexpr float FRAME_TIME = 1.f / 60.f;   // 화면이 그려지는 속도(초당 60장)에 맞춤
	constexpr float SIZE_SCALE = 2.f;   // 슬라임 그림과 같은 배율

	Animation* burst = m_animator->AddAnimation(L"Burst", L"HitParticle",
		{ 0, FRAME_SIZE * row }, { FRAME_SIZE, FRAME_SIZE }, { FRAME_SIZE, 0 },
		FRAME_COUNT, FRAME_TIME, false);
	if (burst == nullptr)
	{
		Destroy();
		return;
	}
	burst->SetEndEvent([this]() { Destroy(); });
	m_animator->Play(L"Burst");
	SetSize(m_animator->GetFrameSize() * SIZE_SCALE * scale);

	// 매번 똑같아 보이지 않게 절반은 좌우를 뒤집는다
	m_animator->SetFlipX(rand() % 2 == 0);
}
