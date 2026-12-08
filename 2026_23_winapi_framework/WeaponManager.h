#pragma once
#include "Weapon.h"

class Scene;

class WeaponManager
{
	DECLARE_SINGLE(WeaponManager);

public:
	void Init();
	void Release();
public:
	void SetWeapon(WeaponType type);
	WeaponType GetCurWeaponType() { return curWeapon; };
	Weapon* GetCurWeapon();
	Weapon* GetWeapon(WeaponType type);
	bool TryAttack(Vector2 pos);
	
private:
	std::unordered_map<WeaponType, std::unique_ptr<Weapon>> weapons;
	WeaponType curWeapon = WeaponType::Default;


};

