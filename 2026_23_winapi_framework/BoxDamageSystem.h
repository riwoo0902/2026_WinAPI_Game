#pragma once
#include "DamageSystem.h"

class BoxDamageSystem : public DamageSystem
{
public:
    void SetSize(Vec2 size) { m_size = size; }
    Vec2 GetSize() const { return m_size; }
protected:
    bool IsInRange(Object* target) const override;
private:
    Vec2 m_size;
};
