#include "pch.h"
#include "StatManager.h"

// 한 단계에 오르는 양 (SlimeSpawnSpeed, StartSlimeCount, GoldGain, Range, AttackSpeed, Damage, RoundTime 순서)
constexpr float UPGRADE_VALUE[(int)StatType::END] = { 1.f, 10.f, 0.1f, 0.2f, 0.2f, 1.f, 1.f };

void StatManager::Set(StatType type, float value)
{
    m_stats[(int)type] = std::max(value, 0.f);
}

void StatManager::Add(StatType type, float value)
{
    Set(type, m_stats[(int)type] + value);
}

void StatManager::Upgrade(StatType type)
{
    ++m_levels[(int)type];
    Add(type, UPGRADE_VALUE[(int)type]);
}
