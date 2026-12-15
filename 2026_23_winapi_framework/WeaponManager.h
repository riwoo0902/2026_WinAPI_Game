#pragma once
#include "Weapon.h"

class Scene;
class DefaultWeapon;
class SwordWeapon;
class LightningWeapon;
class GasWeapon;
class TurretWeapon;

class WeaponManager
{
	DECLARE_SINGLE(WeaponManager);

public:
	void Init();
	void Update();
	void Reset();
	void Release();
public:
	// canUse가 false인 무기는 장착하지 않고 false를 돌려준다
	bool SetWeapon(WeaponType type);
	bool CanUse(WeaponType type);
	WeaponType GetCurWeaponType() { return curWeapon; };
	Weapon* GetCurWeapon();
	Weapon* GetWeapon(WeaponType type);
	bool TryAttack(Vector2 pos);
private:
	template<class T>
	T* AddWeapon(WeaponType type)
	{
		auto weapon = std::make_unique<T>();
		T* raw = weapon.get();
		raw->Init();
		weapons[type] = std::move(weapon);
		return raw;
	}
public:
	// 무기마다의 값을 바로 바꿀 때 쓴다 : GET_SINGLE(WeaponManager)->sword->radius += 8;
	DefaultWeapon* defaultWeapon = nullptr;
	SwordWeapon* sword = nullptr;
	LightningWeapon* lightning = nullptr;
	GasWeapon* gas = nullptr;
	TurretWeapon* turret = nullptr;
private:
	std::unordered_map<WeaponType, std::unique_ptr<Weapon>> weapons;
	WeaponType curWeapon = WeaponType::Default;

};
