#include "pch.h"
#include "SpinEffect.h"
#include "Animator.h"
#include "ResourceManager.h"

SpinEffect::SpinEffect()
{
	m_fillTex = GET_SINGLE(ResourceManager)->GetTexture(L"AttackCircleFill");

	m_animator = AddComponent<Animator>();
	Animation* spin = m_animator->AddAnimation(L"Spin", L"AttackCircle",
		{ 0,0 }, { 32,32 }, { 32,0 }, 8, 0.04f, false);
	if (spin == nullptr)
	{
		Destroy();
		return;
	}
	spin->SetEndEvent([this]() {Destroy();});
	m_animator->Play(L"Spin");
}

void SpinEffect::Render(HDC hdc)
{
	// 원 안쪽을 옅게 채운다 (도는 점선 테두리는 Animator가 그 위에 그린다)
	constexpr BYTE FILL_ALPHA = 38;
	Utils::DrawTextureAlpha(hdc, m_fillTex, GetPos(), GetSize(), FILL_ALPHA);
}
