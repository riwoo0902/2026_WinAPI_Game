#include "pch.h"
#include "AttackRange.h"
#include "Animator.h"
#include "StatManager.h"
#include "Sword.h"

AttackRange::AttackRange()
{
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"RangeCircle",
		{ 0,0 }, { 64,64 }, { 64,0 }, 8, 0.08f);
	m_animator->Play(L"Idle");
	m_baseSize = m_animator->GetFrameSize();
	SetSize(m_baseSize);

	m_weapon = std::make_unique<Sword>();
}

void AttackRange::Update()
{
	SetPos(GET_MOUSEPOS / (float)SCALE);
	m_weapon->Update();

	float range = GET_SINGLE(StatManager)->Get(StatType::Range);
	m_baseSize = { range * 2.f, range * 2.f };

	constexpr float PULSE_TIME = 0.05f;
	constexpr float PULSE_SCALE = 0.1f;
	if (m_coolTimer > 0.f)
		m_coolTimer -= fDT;

	float speed = GET_SINGLE(StatManager)->Get(StatType::AttackSpeed);
	if (GET_KEY(Key::LBUTTON) && m_coolTimer <= 0.f && speed > 0.f)
	{
		m_coolTimer = 1.f / speed;
		m_pulseTimer = PULSE_TIME;
		m_weapon->Attack(GetPos());
	}
	if (m_pulseTimer > 0.f)
		m_pulseTimer = std::max(0.f, m_pulseTimer - fDT);

	float rate = 1.f - m_pulseTimer / PULSE_TIME;
	SetSize(m_baseSize * (1.f + PULSE_SCALE * std::sin(rate * PI)));
}
