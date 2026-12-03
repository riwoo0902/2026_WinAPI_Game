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

void Health::Render(HDC hdc)
{
    // 맞은 적만 표시
    if (m_hp >= m_maxHp)
        return;

    Object* owner = GetOwner();
    Vec2 size = { owner->GetSize().x, 3.f };
    Vec2 pos = owner->GetPos() - Vec2{ 0.f, owner->GetSize().y / 2.f + 4.f };
    Utils::DrawAlpha(hdc, pos, size, RGB(60, 0, 0), 255);

    float rate = (float)m_hp / (float)m_maxHp;
    Vec2 fill = { size.x * rate, size.y };
    Vec2 fillPos = { pos.x - (size.x - fill.x) / 2.f, pos.y };
    Utils::DrawAlpha(hdc, fillPos, fill, RGB(0, 220, 0), 255);
}
