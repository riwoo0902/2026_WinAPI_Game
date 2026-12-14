#include "pch.h"
#include "Health.h"
#include "Object.h"

Health::Health(long long maxHp)
    : m_maxHp(std::max(maxHp, 1LL))
    , m_hp(m_maxHp)
{
}

void Health::TakeDamage(long long damage)
{
    if (IsDead() || damage <= 0)
        return;

    m_hp -= damage;
    if (m_hitEvent)
        m_hitEvent();

    if (m_hp > 0)
        return;

    m_hp = 0;
    if (m_deadEvent)
        m_deadEvent();
    GetOwner()->Destroy();
}

void Health::SetMaxHp(long long maxHp)
{
    m_maxHp = std::max(maxHp, 1LL);
    m_hp = m_maxHp;
}
