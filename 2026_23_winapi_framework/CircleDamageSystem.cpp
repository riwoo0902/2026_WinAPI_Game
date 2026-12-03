#include "pch.h"
#include "CircleDamageSystem.h"
#include "Object.h"

bool CircleDamageSystem::IsInRange(Object* target) const
{
    // 대상도 원으로 본다
    float r = m_radius + target->GetSize().x / 2.f;
    return (GetCenter() - target->GetPos()).LengthSquared() < r * r;
}
