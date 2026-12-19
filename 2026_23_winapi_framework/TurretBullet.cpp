#include "pch.h"
#include "TurretBullet.h"
#include "TurretWeapon.h"
#include "WeaponManager.h"
#include "EnemyManager.h"
#include "ResourceManager.h"
#include "Health.h"

TurretBullet::TurretBullet()
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"TurretBullet");
	SetSize({ 8, 8 });
}

void TurretBullet::Init(Vector2 dir, float speed, float maxDistance)
{
	m_dir = dir;
	m_speed = speed;
	m_remainDistance = maxDistance;
}

void TurretBullet::Update()
{
	float move = m_speed * fDT;
	Translate(m_dir * move);

	m_remainDistance -= move;
	if (m_remainDistance <= 0.f)
	{
		Destroy();
		return;
	}

	for (Object* enemy : GET_SINGLE(EnemyManager)->GetEnemies())
	{
		if (enemy->IsDead() || !enemy->IsActive())
			continue;
		if (!Math::InCircle(GetPos(), GetSize().x / 2,
			enemy->GetPos(), enemy->GetSize().x / 2))
			continue;

		Destroy();

		TurretWeapon* weapon = GET_SINGLE(WeaponManager)->turret;
		Health* health = enemy->GetComponent<Health>();
		if (weapon != nullptr && health != nullptr)
			health->TakeDamage((long long)std::round(weapon->GetDamage()));
		return;
	}
}

void TurretBullet::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_texture, GetPos(), GetSize());
}
