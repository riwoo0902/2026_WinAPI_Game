#include "pch.h"
#include "AttackRange.h"
#include "Animator.h"
#include "StatManager.h"
#include "WeaponManager.h"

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

	GET_SINGLE(WeaponManager)->Update();

	//float range = GET_SINGLE(StatManager)->Get(StatType::Range);
	float weaponRadius = GET_SINGLE(WeaponManager)->GetCurWeapon()->radius;
	m_baseSize = { weaponRadius * 2, weaponRadius * 2 };

	constexpr float PULSE_TIME = 0.05f;
	constexpr float PULSE_SCALE = 0.1f;
	if (GET_KEYDOWN(Key::LBUTTON))
	{
		m_pulseTimer = PULSE_TIME;
		GET_SINGLE(WeaponManager)->
			TryAttack(Input::GetMousePos());
	}
	if (m_pulseTimer > 0.f)
		m_pulseTimer = std::max(0.f, m_pulseTimer - fDT);

	float rate = 1.f - m_pulseTimer / PULSE_TIME;
	SetSize(m_baseSize * (1.f + PULSE_SCALE * std::sin(rate * PI)));
}

void AttackRange::Attack()
{
	/*auto* stat = GET_SINGLE(StatManager);
	m_damageSystem.SetCenter(GetPos());
	m_damageSystem.SetRadius(stat->Get(StatType::Range));
	m_damageSystem.Attack((long long)stat->Get(StatType::Damage));*/
}
