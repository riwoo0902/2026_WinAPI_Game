#pragma once

class Weapon
{
public:
    Weapon() = default;
    virtual ~Weapon() = default;
public:
    virtual void Update() {}
    virtual void Attack(Vec2 pos) abstract;
};
