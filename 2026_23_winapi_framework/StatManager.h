#pragma once

// 모든 무기가 같이 쓰는 공용 스텟 (무기별 스텟은 각 무기 클래스가 가짐)
enum class StatType
{
    SlimeSpawnSpeed,   // 슬라임 생성 속도 (초당 생성 수)
    StartSlimeCount,   // 초기 슬라임 수
    GoldGain,          // 골드 획득량 (배율)
    Range,             // 공격 범위 (무기 범위에 곱하는 배율)
    AttackSpeed,       // 공격 속도 (무기 공격 속도에 곱하는 배율)
    Damage,            // 공격력 (무기 공격력에 더하는 값)
    RoundTime,         // 라운드 시간 (초)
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
    // SlimeSpawnSpeed, StartSlimeCount, GoldGain, Range, AttackSpeed, Damage, RoundTime 순서
    float m_stats[(int)StatType::END] = { 3.f, 30.f, 1.f, 1.f, 1.f, 0.f, 30.f };
    int m_levels[(int)StatType::END] = {};
};
