#pragma once

enum class StatType
{
    Damage,
    AttackSpeed,
    Range,
    ExtraSpinChance,   // 검: 추가 회전 확률 (0~1)
    OtherSpinCount,    // 검: 다른 곳 회전 수
    END
};

class StatManager
{
    DECLARE_SINGLE(StatManager);
public:
    void Set(StatType type, float value);
    void Add(StatType type, float value);
    void Upgrade(StatType type);
public:
    float Get(StatType type) const { return m_stats[(int)type]; }
    int GetLevel(StatType type) const { return m_levels[(int)type]; }
private:
    // Damage, AttackSpeed, Range, ExtraSpinChance, OtherSpinCount 순서
    float m_stats[(int)StatType::END] = { 1.f, 1.f, 32.f, 0.f, 0.f };
    int m_levels[(int)StatType::END] = {};
};
