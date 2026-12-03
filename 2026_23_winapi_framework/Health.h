#pragma once
#include "Component.h"

class Health : public Component
{
public:
    Health(long long maxHp = 10);
public:
    void Render(HDC hdc) override;
public:
    void TakeDamage(long long damage);
    void SetMaxHp(long long maxHp);
    void SetDeadEvent(std::function<void()> fn) { m_deadEvent = std::move(fn); }
public:
    long long GetHp() const { return m_hp; }
    long long GetMaxHp() const { return m_maxHp; }
    bool IsDead() const { return m_hp <= 0; }
private:
    std::function<void()> m_deadEvent;
    long long m_maxHp;
    long long m_hp;
};
