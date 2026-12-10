#include "pch.h"
#include "LightningWeapon.h"
#include "Object.h"
#include "Health.h"
#include "EnemyManager.h"

void LightningWeapon::Init()
{
    attackSpeed = 1000;
    radius = 32;
    Damage = 3;
}

bool LightningWeapon::CanAttack()
{
	return true;
}

void LightningWeapon::Attack(Vector2 pos)
{
    m_lastAttackTime = Time::GetTime();

    // 도는 중에 명단이 바뀔 수 있어서 복사본으로
    vector<Object*> enemies = GET_SINGLE(EnemyManager)->GetEnemies();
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

	EventBus<LightningAttackEffectEvt>::Raise( { pos } );
}
