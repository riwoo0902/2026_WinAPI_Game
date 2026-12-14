#include "pch.h"
#include "Slime.h"
#include "Animator.h"
#include "BoxCollider.h"
#include "Health.h"
#include "EnemyManager.h"
#include "CurrencyManager.h"
#include "Slow.h"

Slime::Slime()
{
	m_animator = AddComponent<Animator>();
	m_animator->AddAnimation(L"Idle", L"Slime",
		{ 0,0 }, { 24,16 }, { 24,0 }, 4, 0.15f);
	m_animator->Play(L"Idle");
	SetSize(m_animator->GetFrameSize());

	AddComponent<BoxCollider>();

	Health* health = AddComponent<Health>(5);
	health->SetDeadEvent([]()
		{
			GET_SINGLE(CurrencyManager)->Add(CurrencyType::Gold, 10);
			GET_SINGLE(EnemyManager)->AddKill();
		});

	GET_SINGLE(EnemyManager)->Register(this);
	SetTarget();
}

Slime::~Slime()
{
	GET_SINGLE(EnemyManager)->Unregister(this);
}

void Slime::Update()
{
	constexpr float SPEED = 10.f;
	constexpr float MOVE_TIME = 2.f;
	constexpr float REST_TIME = 1.f;

	m_timer += fDT;
	if (!m_isMoving)
	{
		if (m_timer >= REST_TIME)
		{
			m_timer -= REST_TIME;
			m_isMoving = true;
			SetTarget();
		}
		return;
	}

	if (m_timer >= MOVE_TIME)
	{
		m_timer -= MOVE_TIME;
		m_isMoving = false;
		return;
	}

	Vec2 dir = m_target - GetPos();
	if (dir.Length() < 2.f)
	{
		SetTarget();
		return;
	}

	float speed = SPEED;
	Slow* slow = GetComponent<Slow>();
	if (slow != nullptr)
		speed *= slow->GetSpeedRate();

	Translate(dir.Normalized() * speed * fDT);
	m_animator->SetFlipX(dir.x < 0.f);
}

void Slime::SetTarget()
{
	m_target = Vec2(rand() % WINDOW_WIDTH, rand() % WINDOW_HEIGHT);
}
