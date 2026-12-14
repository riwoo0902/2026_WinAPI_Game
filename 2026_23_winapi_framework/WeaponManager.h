#pragma once
#include "Weapon.h"

class Scene;

class WeaponManager
{
	DECLARE_SINGLE(WeaponManager);

public:
	void Init();
	void Update();
	void Reset();
	void Release();
public:
	void SetWeapon(WeaponType type);
	WeaponType GetCurWeaponType() { return curWeapon; };
	Weapon* GetCurWeapon();
	Weapon* GetWeapon(WeaponType type);
	// 업그레이드용 : GET_SINGLE(WeaponManager)->GetWeapon<SwordWeapon>(WeaponType::Sword)->radius += 8;
	template<class T>
	T* GetWeapon(WeaponType type) { return dynamic_cast<T*>(GetWeapon(type)); }
	bool TryAttack(Vector2 pos);

private:
	std::unordered_map<WeaponType, std::unique_ptr<Weapon>> weapons;
	WeaponType curWeapon = WeaponType::Default;

};
