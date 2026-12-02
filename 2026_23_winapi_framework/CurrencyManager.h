#pragma once

enum class CurrencyType
{
    Gold,
    Dia,
    END
};

class CurrencyManager
{
    DECLARE_SINGLE(CurrencyManager);
public:
    void Add(CurrencyType type, long long amount);
    bool Spend(CurrencyType type, long long cost);
    void Reset(CurrencyType type);
public:
    long long Get(CurrencyType type) const { return m_amounts[(int)type]; }
    long long GetTotal(CurrencyType type) const { return m_totals[(int)type]; }
    bool CanBuy(CurrencyType type, long long cost) const { return m_amounts[(int)type] >= cost; }
    void SetBonus(CurrencyType type, float bonus) { m_bonus[(int)type] = bonus; }
    float GetBonus(CurrencyType type) const { return m_bonus[(int)type]; }
public:
    static const wchar_t* GetEventName(CurrencyType type);
private:
    long long m_amounts[(int)CurrencyType::END] = {};
    long long m_totals[(int)CurrencyType::END] = {};   // 누적
    float m_bonus[(int)CurrencyType::END] = {};        // 환생 보너스
};
