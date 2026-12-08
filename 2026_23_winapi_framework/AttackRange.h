#pragma once
#include "Object.h"
#include "Weapon.h"

class Animator;
class AttackRange :
    public Object
{
public:
    AttackRange();
    void Update() override;
private:
    Animator* m_animator;
    std::unique_ptr<Weapon> m_weapon;
    Vec2 m_baseSize;
    float m_pulseTimer = 0.f;
    float m_coolTimer = 0.f;
};
