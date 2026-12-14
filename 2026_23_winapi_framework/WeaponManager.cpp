#include "pch.h"
#include "WeaponManager.h"
#include "DefaultWeapon.h"
#include "SwordWeapon.h"
#include "LightningWeapon.h"
#include "GasWeapon.h"
#include "TurretWeapon.h"
#include "Scene.h"

void WeaponManager::Init()
{
	weapons[WeaponType::Default] = std::make_unique<DefaultWeapon>();
	GetWeapon(WeaponType::Default)->Init();
	GetWeapon(WeaponType::Default)->canUse = true;

	weapons[WeaponType::Sword] = std::make_unique<SwordWeapon>();
	GetWeapon(WeaponType::Sword)->Init();

	weapons[WeaponType::Lightning] = std::make_unique<LightningWeapon>();
	GetWeapon(WeaponType::Lightning)->Init();

	weapons[WeaponType::Gas] = std::make_unique<GasWeapon>();
	GetWeapon(WeaponType::Gas)->Init();

	weapons[WeaponType::Turret] = std::make_unique<TurretWeapon>();
	GetWeapon(WeaponType::Turret)->Init();

	curWeapon = WeaponType::Sword;
}

void WeaponManager::Update()
{
	Weapon* currentWeapon = GetCurWeapon();
	if (currentWeapon != nullptr)
		currentWeapon->Update();
}

void WeaponManager::Reset()
{
	for (auto& [type, weapon] : weapons)
		weapon->Reset();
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


