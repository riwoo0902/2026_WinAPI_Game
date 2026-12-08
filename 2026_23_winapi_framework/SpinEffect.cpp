#include "pch.h"
#include "SpinEffect.h"
#include "Animator.h"

SpinEffect::SpinEffect()
{
	m_animator = AddComponent<Animator>();
	Animation* spin = m_animator->AddAnimation(L"Spin", L"RangeCircle",
		{ 0,0 }, { 64,64 }, { 64,0 }, 8, 0.03f, false);
	if (spin == nullptr)
	{
		Destroy();
		return;
	}
	spin->SetEndEvent([this]() {Destroy();});
	m_animator->Play(L"Spin");
}
