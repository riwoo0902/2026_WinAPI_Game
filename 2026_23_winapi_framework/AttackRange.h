#pragma once
#include "Object.h"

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
    Animator* m_animator;
    Texture* m_fillTex = nullptr;
    Vec2 m_baseSize;
    float m_pulseTimer = 0.f;
};
