#include "pch.h"
#include "DamageSystem.h"
#include "EnemyManager.h"
#include "Object.h"
#include "Health.h"

int DamageSystem::Attack(long long damage)
{
    int count = 0;
    // 도는 중에 명단이 바뀔 수 있어서 복사본으로
    vector<Object*> enemies = GET_SINGLE(EnemyManager)->GetEnemies();
    for (Object* enemy : enemies)
    {
        if (enemy->IsDead() || !enemy->IsActive())
            continue;
        if (!IsInRange(enemy))
            continue;

        Health* health = enemy->GetComponent<Health>();
        if (health == nullptr || health->IsDead())
            continue;

        health->TakeDamage(damage);
        ++count;
    }
    return count;
}
