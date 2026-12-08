#pragma once
#include "Weapon.h"
class DefaultWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
};

