#include "pch.h"
#include "Splash.h"
#include "Animator.h"

Splash::Splash()
{
    m_animator = AddComponent<Animator>();
    Animation* splash = m_animator->AddAnimation(L"Splash", L"Player_splash",
        { 0,0 }, { 70,96 }, { 70,0 }, 10, 0.02f);
    splash->SetEndEvent([this]() {Destroy();});
    m_animator->Play(L"Splash");
    SetSize(m_animator->GetFrameSize());
}

void Splash::Update()
{
    /*if (m_animator->IsFinished())
        Destroy();*/
}