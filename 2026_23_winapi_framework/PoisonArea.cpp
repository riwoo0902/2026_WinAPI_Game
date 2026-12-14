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

	GasWeapon* gas = GET_SINGLE(WeaponManager)->GetWeapon<GasWeapon>(WeaponType::Gas);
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
	constexpr float FADE_TIME = 0.5f;
	constexpr float MAX_ALPHA = 160.f;

	// 사라지기 직전에 서서히 흐려짐
	float rate = std::min(m_remain / FADE_TIME, 1.f);
	Utils::DrawTextureAlpha(hdc, m_texture, GetPos(), GetSize(), (BYTE)(MAX_ALPHA * rate));
}
