#include "pch.h"
#include "AttackRange.h"
#include "Animator.h"
#include "StatManager.h"

AttackRange::AttackRange()
{
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"RangeCircle",
		{ 0,0 }, { 64,64 }, { 64,0 }, 8, 0.08f);
	m_animator->Play(L"Idle");
	m_baseSize = m_animator->GetFrameSize();
	SetSize(m_baseSize);
}

void AttackRange::Update()
{
	SetPos(GET_MOUSEPOS / (float)SCALE);

	float range = GET_SINGLE(StatManager)->Get(StatType::Range);
	m_baseSize = { range * 2.f, range * 2.f };

	constexpr float PULSE_TIME = 0.15f;
	constexpr float PULSE_SCALE = 0.3f;
	if (GET_KEYDOWN(Key::LBUTTON))
	{
		m_pulseTimer = PULSE_TIME;
		Attack();
	}
	if (m_pulseTimer > 0.f)
		m_pulseTimer = std::max(0.f, m_pulseTimer - fDT);

	float rate = 1.f - m_pulseTimer / PULSE_TIME;
	SetSize(m_baseSize * (1.f + PULSE_SCALE * std::sin(rate * PI)));
}

void AttackRange::Attack()
{
	auto* stat = GET_SINGLE(StatManager);
	m_damageSystem.SetCenter(GetPos());
	m_damageSystem.SetRadius(stat->Get(StatType::Range));
	m_damageSystem.Attack((long long)stat->Get(StatType::Damage));
}
