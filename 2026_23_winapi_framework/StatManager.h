#pragma once

enum class StatType
{
    Damage,
    AttackSpeed,
    Range,
    END
};

class StatManager
{
    DECLARE_SINGLE(StatManager);
public:
    void Set(StatType type, float value);
    void Add(StatType type, float value);
public:
    float Get(StatType type) const { return m_stats[(int)type]; }
private:
    // Damage, AttackSpeed, Range ¼ø¼­
    float m_stats[(int)StatType::END] = { 1.f, 1.f, 32.f };
};
