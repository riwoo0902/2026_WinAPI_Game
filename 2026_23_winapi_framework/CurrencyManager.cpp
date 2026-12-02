#include "pch.h"
#include "CurrencyManager.h"

void CurrencyManager::Add(CurrencyType type, long long amount)
{
    if (amount <= 0)
        return;
    long long value = (long long)(amount * (1.0 + m_bonus[(int)type]));
    m_amounts[(int)type] += value;
    m_totals[(int)type] += value;
    EventBus::Raise(GetEventName(type));
}

bool CurrencyManager::Spend(CurrencyType type, long long cost)
{
    if (!CanBuy(type, cost))
        return false;
    m_amounts[(int)type] -= cost;
    EventBus::Raise(GetEventName(type));
    return true;
}

void CurrencyManager::Reset(CurrencyType type)
{
    m_amounts[(int)type] = 0;
    m_totals[(int)type] = 0;
    EventBus::Raise(GetEventName(type));
}

const wchar_t* CurrencyManager::GetEventName(CurrencyType type)
{
    switch (type)
    {
    case CurrencyType::Gold:
        return L"GoldChanged";
    case CurrencyType::Dia:
        return L"DiaChanged";
    }
    return L"";
}
