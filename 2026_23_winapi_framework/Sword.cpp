#include "pch.h"
#include "Sword.h"
#include "StatManager.h"
#include "EnemyManager.h"
#include "SceneManager.h"
#include "SpinEffect.h"

void Sword::Update()
{
	if (!m_isExtra)
		return;

	m_extraTimer -= fDT;
	if (m_extraTimer > 0.f)
		return;

	m_isExtra = false;
	Spin(m_extraPos, true);
}

void Sword::Attack(Vec2 pos)
{
	auto* stat = GET_SINGLE(StatManager);
	Spin(pos, false);

	// 다른 곳에서도 회전
	int count = (int)stat->Get(StatType::OtherSpinCount);
	const vector<Object*>& enemies = GET_SINGLE(EnemyManager)->GetEnemies();
	for (int i = 0; i < count && !enemies.empty(); ++i)
	{
		Object* enemy = enemies[rand() % enemies.size()];
		Spin(enemy->GetPos(), true);
	}

	// 확률적으로 추가 회전
	constexpr float EXTRA_DELAY = 0.15f;
	float chance = stat->Get(StatType::ExtraSpinChance);
	if (rand() % 100 < (int)(chance * 100.f))
	{
		m_isExtra = true;
		m_extraTimer = EXTRA_DELAY;
		m_extraPos = pos;
	}
}

void Sword::Spin(Vec2 pos, bool effect)
{
	auto* stat = GET_SINGLE(StatManager);
	float range = stat->Get(StatType::Range);
	m_damageSystem.SetCenter(pos);
	m_damageSystem.SetRadius(range);
	m_damageSystem.Attack((long long)stat->Get(StatType::Damage));

	if (!effect)
		return;

	SpinEffect* spin = GET_SINGLE(SceneManager)->GetCurScene()->AddObject<SpinEffect>(Layer::Effect);
	spin->SetPos(pos);
	spin->SetSize({ range * 2.f, range * 2.f });
}
