#include "pch.h"
#include "Weapon.h"
#include "Object.h"
#include "Health.h"
#include "EnemyManager.h"

bool Weapon::IsCoolTimeEnd() const
{
	if (attackSpeed <= 0.f)
		return false;
	return m_lastAttackTime + 1.f / attackSpeed <= Time::GetTime();
}

vector<Object*> Weapon::CircleAttack(Vector2 pos, float radius, float damage)
{
	vector<Object*> hits;

	// 도는 중에 적이 추가돼도 안전하도록 인덱스로 (삭제는 Flush 에서만 일어남)
	const vector<Object*>& enemies = GET_SINGLE(EnemyManager)->GetEnemies();
	size_t count = enemies.size();
	for (size_t i = 0; i < count; ++i)
	{
		Object* enemy = enemies[i];
		if (enemy->IsDead() || !enemy->IsActive())
			continue;
		if (!Math::InCircle(pos, radius,
			enemy->GetPos(), enemy->GetSize().x / 2))
			continue;

		Health* health = enemy->GetComponent<Health>();
		if (health == nullptr || health->IsDead())
			continue;

		hits.push_back(enemy);
		health->TakeDamage((long long)std::round(damage));
	}
	return hits;
}
