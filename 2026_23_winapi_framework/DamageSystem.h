#pragma once

class Object;
class DamageSystem
{
public:
    DamageSystem() = default;
    virtual ~DamageSystem() = default;
public:
    int Attack(long long damage);
public:
    void SetCenter(Vec2 center) { m_center = center; }
    Vec2 GetCenter() const { return m_center; }
protected:
    virtual bool IsInRange(Object* target) const abstract;
private:
    Vec2 m_center;
};
