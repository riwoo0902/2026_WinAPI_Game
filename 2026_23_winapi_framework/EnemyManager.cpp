#include "pch.h"
#include "EnemyManager.h"

void EnemyManager::Register(Object* enemy)
{
    m_enemies.push_back(enemy);
}

void EnemyManager::Unregister(Object* enemy)
{
    std::erase(m_enemies, enemy);
}
