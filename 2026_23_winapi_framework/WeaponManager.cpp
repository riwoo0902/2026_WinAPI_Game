#include "pch.h"
#include "WeaponManager.h"
#include "DefaultWeapon.h"
#include "SwordWeapon.h"
#include "LightningWeapon.h"
#include "Scene.h"

void WeaponManager::Init()
{
	weapons[WeaponType::Default] = std::make_unique<DefaultWeapon>();
	GetWeapon(WeaponType::Default)->Init();

	weapons[WeaponType::Sword] = std::make_unique<SwordWeapon>();
	GetWeapon(WeaponType::Sword)->Init();

	weapons[WeaponType::Lightning] = std::make_unique<LightningWeapon>();
	GetWeapon(WeaponType::Lightning)->Init();

	curWeapon = WeaponType::Sword;
}

void WeaponManager::Release()
{
	weapons.clear();
}

Weapon* WeaponManager::GetCurWeapon()
{
	return GetWeapon(GetCurWeaponType());
}

Weapon* WeaponManager::GetWeapon(WeaponType type)
{
	return weapons[type].get();
}

void WeaponManager::SetWeapon(WeaponType type)
{
	curWeapon = type;
}

bool WeaponManager::TryAttack(Vector2 pos)
{
	Weapon* currentWeapon = GetWeapon(curWeapon);
	if (currentWeapon == nullptr || !currentWeapon->CanAttack())
		return false;
	currentWeapon->Attack(pos);
	return true;
}


