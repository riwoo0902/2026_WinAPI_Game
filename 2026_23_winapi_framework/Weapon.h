#pragma once

class Weapon
{
public:
	Weapon() = default;
	virtual ~Weapon() = default;
public:
	virtual void Init() abstract;
	virtual bool CanAttack() abstract;
	virtual void Attack(Vector2 pos) abstract;
public:
	float radius;
	float Damage;
	float attackSpeed;
protected:
	float m_lastAttackTime = -10000;
};

