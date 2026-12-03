#include "pch.h"
#include "StatManager.h"

void StatManager::Set(StatType type, float value)
{
    m_stats[(int)type] = std::max(value, 0.f);
}

void StatManager::Add(StatType type, float value)
{
    Set(type, m_stats[(int)type] + value);
}
