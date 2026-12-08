#pragma once
#include "Object.h"
#include "CircleDamageSystem.h"

class Animator;
class AttackRange :
    public Object
{
public:
    AttackRange();
    void Update() override;
private:
    void Attack();
private:
    Animator* m_animator;
    //CircleDamageSystem m_damageSystem;
    Vec2 m_baseSize;
    float m_pulseTimer = 0.f;
};
