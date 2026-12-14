#pragma once
#include "Object.h"
#include "CircleDamageSystem.h"

class Animator;
class Texture;
class AttackRange :
    public Object
{
public:
    AttackRange();
    void Update() override;
    void Render(HDC hdc) override;
protected:
    void StartPulse();
    void UpdateSize();
private:
    void Attack();
private:
    Animator* m_animator;
    Texture* m_fillTex = nullptr;
    //CircleDamageSystem m_damageSystem;
    Vec2 m_baseSize;
    float m_pulseTimer = 0.f;
};
