#include "pch.h"
#include "BoxDamageSystem.h"
#include "Object.h"

bool BoxDamageSystem::IsInRange(Object* target) const
{
    // 대상도 사각형으로 본다
    Vec2 half = (m_size + target->GetSize()) / 2.f;
    Vec2 diff = GetCenter() - target->GetPos();
    return std::fabs(diff.x) < half.x && std::fabs(diff.y) < half.y;
}
