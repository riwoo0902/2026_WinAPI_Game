#pragma once
#include "Weapon.h"
#include "CircleDamageSystem.h"

class Sword : public Weapon
{
public:
    void Update(); //override;
    void Attack(Vec2 pos) override;
private:
    void Spin(Vec2 pos, bool effect);
private:
    CircleDamageSystem m_damageSystem;
    Vec2 m_extraPos;
    float m_extraTimer = 0.f;
    bool m_isExtra = false;   // 추가 회전 대기중
};
