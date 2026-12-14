#include "pch.h"
#include "EnemyManager.h"
#include "Object.h"

void EnemyManager::Register(Object* enemy)
{
    m_enemies.push_back(enemy);
}

void EnemyManager::Unregister(Object* enemy)
{
    std::erase(m_enemies, enemy);
}

vector<Object*> EnemyManager::GetAliveEnemies() const
{
    vector<Object*> alive;
    for (Object* enemy : m_enemies)
    {
        if (enemy->IsDead() || !enemy->IsActive())
            continue;
        alive.push_back(enemy);
    }
    return alive;
}
