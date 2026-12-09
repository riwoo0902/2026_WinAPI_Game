#include "pch.h"
#include "SwordWeapon.h"
#include "Object.h"
#include "Health.h"
#include "EnemyManager.h"

void SwordWeapon::Init()
{
    attackSpeed = 1000;
    radius = 32;
    Damage = 1;
    AdditionalAttack = 3;
}

bool SwordWeapon::CanAttack()
{
    return m_lastAttackTime + attackSpeed <= Time::GetTime();
}

void SwordWeapon::Attack(Vector2 pos)
{
    m_lastAttackTime = Time::GetTime();

    vector<Object*> enemies = GET_SINGLE(EnemyManager)->GetEnemies();
    SwordAttack(enemies, pos);
    
    if (AdditionalAttack <= 0) return;

    int enemieCount = enemies.size();

    if (enemieCount <= 0) return;

    for (int i = 0; i < AdditionalAttack; ++i)
    {
        int j = rand() % enemieCount;
        SwordAttack(enemies, enemies[j]->GetPos());
    }
}

void SwordWeapon::SwordAttack(vector<Object*>& enemies, Vector2 pos)
{
    for (Object* enemy : enemies)
    {
        if (enemy->IsDead() || !enemy->IsActive())
            continue;
        if (!Math::InCircle(pos, radius,
            enemy->GetPos(), enemy->GetSize().x / 2))
            continue;

        Health* health = enemy->GetComponent<Health>();
        if (health == nullptr || health->IsDead())
            continue;

        health->TakeDamage(Damage);
    }

    EventBus<SwordAttackEffectEvt>::Raise({ pos });
}
