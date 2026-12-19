#include "pch.h"
#include "AutoAttackRange.h"
#include "EnemyManager.h"
#include "WeaponManager.h"
#include "SoundManager.h"

// 목표까지 남은 거리 중 1초에 다가가는 비율 (클수록 빨리 따라붙는다)
const float FOLLOW_RATE = 4.f;
// 목표가 원 안에 들어온 뒤 때리기 전에 멈춰 있는 시간
const float AIM_TIME = 0.2f;
// 때린 뒤 쉬는 시간
const float REST_TIME = 0.7f;
// 공격 소리 크기 (0 ~ 1)
const float ATTACK_VOLUME = 1.f;

void AutoAttackRange::Update()
{
	if (m_state == State::Find)
		FindUpdate();
	else if (m_state == State::Move)
		MoveUpdate();
	else if (m_state == State::Aim)
		AimUpdate();
	else
		RestUpdate();

	UpdateSize();
}

void AutoAttackRange::FindUpdate()
{
	m_target = FindNearest();
	if (m_target != nullptr)
		m_state = State::Move;
}

void AutoAttackRange::MoveUpdate()
{
	// 쫓아가던 슬라임이 죽었으면 바로 다시 찾는다
	if (!IsAlive(m_target))
	{
		m_target = nullptr;
		m_state = State::Find;
		return;
	}

	// 남은 거리의 일정 비율만큼만 다가간다
	// 멀 때는 많이, 가까울 때는 조금 움직여서 출발은 빠르고 도착은 느리게 보인다
	Vec2 diff = m_target->GetPos() - GetPos();
	float rate = std::min(FOLLOW_RATE * fDT, 1.f);
	SetPos(GetPos() + diff * rate);

	// 목표가 원 안에 들어왔으면 멈추고 조준
	float radius = GET_SINGLE(WeaponManager)->GetCurWeapon()->GetRadius();
	if (diff.Length() < radius)
	{
		m_timer = 0.f;
		m_state = State::Aim;
	}
}

void AutoAttackRange::AimUpdate()
{
	m_timer += fDT;
	if (m_timer < AIM_TIME)
		return;

	// 게임에서 클릭했을 때와 똑같은 공격을 원이 있는 자리에 쓴다
	// 무기 쿨타임이 남아 있으면 false가 돌아오니까, 그때는 다음 프레임에 다시 시도한다
	if (!GET_SINGLE(WeaponManager)->TryAttack(GetPos()))
		return;

	// 소리는 DemoTitleScene::InitSound에서 등록해 둔 것을 이름으로 찾아서 튼다
	GET_SINGLE(SoundManager)->Play("TitleAttack", ATTACK_VOLUME);
	StartPulse();
	m_target = nullptr;
	m_timer = 0.f;
	m_state = State::Rest;
}

void AutoAttackRange::RestUpdate()
{
	m_timer += fDT;
	if (m_timer >= REST_TIME)
		m_state = State::Find;
}

Object* AutoAttackRange::FindNearest()
{
	Object* nearest = nullptr;
	float nearestDist = 0.f;

	// 떨어지는 중인 슬라임은 아직 이 명단에 없어서 목표가 되지 않는다
	const vector<Object*>& enemies = GET_SINGLE(EnemyManager)->GetEnemies();
	for (Object* enemy : enemies)
	{
		if (enemy->IsDead())
			continue;

		// 가장 가까운 것만 고르면 되니까 루트를 안 씌운 거리(제곱)끼리 비교한다
		float dist = (enemy->GetPos() - GetPos()).LengthSquared();
		if (nearest == nullptr || dist < nearestDist)
		{
			nearest = enemy;
			nearestDist = dist;
		}
	}
	return nearest;
}

bool AutoAttackRange::IsAlive(Object* target)
{
	// 죽은 슬라임은 메모리에서 지워지면서 명단에서도 빠진다
	// 지워진 것을 건드리면 안 되니까, 아직 명단에 있는지부터 확인한다
	bool isInList = false;
	const vector<Object*>& enemies = GET_SINGLE(EnemyManager)->GetEnemies();
	for (Object* enemy : enemies)
	{
		if (enemy == target)
			isInList = true;
	}
	if (!isInList)
		return false;

	return !target->IsDead();
}
