#pragma once
#include "DamageSystem.h"

class CircleDamageSystem : public DamageSystem
{
public:
    void SetRadius(float radius) { m_radius = radius; }
    float GetRadius() const { return m_radius; }
protected:
    bool IsInRange(Object* target) const override;
private:
    float m_radius = 0.f;
};
