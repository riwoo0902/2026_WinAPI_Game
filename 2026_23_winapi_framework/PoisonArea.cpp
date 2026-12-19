#include "pch.h"
#include "PoisonArea.h"
#include "ResourceManager.h"
#include "EnemyManager.h"
#include "WeaponManager.h"
#include "GasWeapon.h"
#include "Health.h"
#include "Slow.h"

void PoisonArea::Init(float radius, float duration)
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"GasCloud");
	m_radius = radius;
	m_remain = duration;
	SetSize({ radius * 2, radius * 2 });
}

void PoisonArea::Update()
{
	m_remain -= fDT;
	if (m_remain <= 0.f)
	{
		Destroy();
		return;
	}

	GasWeapon* gas = GET_SINGLE(WeaponManager)->gas;
	if (gas == nullptr)
		return;

	bool isTick = false;
	m_tickTimer += fDT;
	if (m_tickTimer >= gas->tickDelay)
	{
		m_tickTimer -= gas->tickDelay;
		isTick = true;
	}

	for (Object* enemy : GET_SINGLE(EnemyManager)->GetAliveEnemies())
	{
		if (!Math::InCircle(GetPos(), m_radius,
			enemy->GetPos(), enemy->GetSize().x / 2))
			continue;

		// 장판을 벗어나면 바로 풀리도록 짧게 계속 걸어줌
		if (gas->isPoolSlow)
			Slow::Apply(enemy, gas->poolSlowRate, 0.1f);

		if (!isTick)
			continue;

		Health* health = enemy->GetComponent<Health>();
		if (health == nullptr || health->IsDead())
			continue;

		health->TakeDamage((long long)std::round(gas->Damage));
		if (health->IsDead())
			gas->OnEnemyKilled(enemy->GetPos());
	}
}

void PoisonArea::Render(HDC hdc)
{
	// 그림은 GasEffect가 그린다. 여기서는 데미지 판정만 한다
}
