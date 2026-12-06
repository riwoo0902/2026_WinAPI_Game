#pragma once
#include "Object.h"

class Animator;
class Slime :
    public Object
{
public:
    Slime();
    ~Slime() override;
    void Update() override;
private:
    void SetTarget();
private:
    Animator* m_animator;
    Vec2 m_target;
    float m_timer = 0.f;
    bool m_isMoving = true;
};
