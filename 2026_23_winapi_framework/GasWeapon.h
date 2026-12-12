#pragma once
#include "Weapon.h"
class GasWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
};

