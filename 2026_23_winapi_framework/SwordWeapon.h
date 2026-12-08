#pragma once
#include "Weapon.h"

class Object;

class SwordWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
	void SwordAttack(vector<Object*>& enemies, Vector2 pos);
public:
	int AdditionalAttack = 0;
};

