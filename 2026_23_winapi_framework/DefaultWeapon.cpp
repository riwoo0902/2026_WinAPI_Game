#include "pch.h"
#include "DefaultWeapon.h"
#include "Object.h"
#include "Health.h"
#include "EnemyManager.h"

void DefaultWeapon::Init()
{
	attackSpeed = 1;
    radius = 32;
    Damage = 1;
}

bool DefaultWeapon::CanAttack()
{
	return IsCoolTimeEnd();
}

void DefaultWeapon::Attack(Vector2 pos)
{
	m_lastAttackTime = Time::GetTime();

    // 도는 중에 적이 추가돼도 안전하도록 인덱스로 (삭제는 Flush 에서만 일어남)
    const vector<Object*>& enemies = GET_SINGLE(EnemyManager)->GetEnemies();
    size_t count = enemies.size();
    for (size_t i = 0; i < count; ++i)
    {
        Object* enemy = enemies[i];
        if (enemy->IsDead() || !enemy->IsActive())
            continue;
        if (!Math::InCircle(pos, GetRadius(),
            enemy->GetPos(), enemy->GetSize().x / 2))
            continue;

        Health* health = enemy->GetComponent<Health>();
        if (health == nullptr || health->IsDead())
            continue;

        health->TakeDamage((long long)std::round(GetDamage()));
    }
}