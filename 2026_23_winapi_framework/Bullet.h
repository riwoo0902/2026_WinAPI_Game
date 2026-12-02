#pragma once
#include "Object.h"

class Bullet :
    public Object
{
public:
    Bullet();
public:
    void Update() override;
    void Render(HDC hdc) override;
private:
    bool IsOutOfBounds() const;
public:
    void SetVelocity(Vector2 velocity)
    {
        m_velocity = velocity;
    }
private:
    Vector2 m_velocity;
};

