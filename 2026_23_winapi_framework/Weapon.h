#pragma once

class Weapon
{
public:
	virtual void Init() abstract;
	virtual bool CanAttack() abstract;
	virtual void Attack(Vector2 pos) abstract;
public:
	float radius;
	float Damage;
	ULONGLONG attackSpeed;
protected:
	ULONGLONG m_lastAttackTime;
};

