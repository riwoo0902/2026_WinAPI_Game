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
	defaultWeapon = AddWeapon<DefaultWeapon>(WeaponType::Default);
	sword = AddWeapon<SwordWeapon>(WeaponType::Sword);
	lightning = AddWeapon<LightningWeapon>(WeaponType::Lightning);
	gas = AddWeapon<GasWeapon>(WeaponType::Gas);
	turret = AddWeapon<TurretWeapon>(WeaponType::Turret);

	// 기본 무기만 처음부터 쓸 수 있다. 나머지는 canUse를 켜 줘야 장착된다
	defaultWeapon->canUse = true;

	curWeapon = WeaponType::Default;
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
	defaultWeapon = nullptr;
	sword = nullptr;
	lightning = nullptr;
	gas = nullptr;
	turret = nullptr;
}

Weapon* WeaponManager::GetCurWeapon()
{
	return GetWeapon(GetCurWeaponType());
}

Weapon* WeaponManager::GetWeapon(WeaponType type)
{
	auto iter = weapons.find(type);
	if (iter == weapons.end())
		return nullptr;
	return iter->second.get();
}

bool WeaponManager::CanUse(WeaponType type)
{
	Weapon* weapon = GetWeapon(type);
	return weapon != nullptr && weapon->canUse;
}

bool WeaponManager::SetWeapon(WeaponType type)
{
	if (!CanUse(type))
		return false;
	curWeapon = type;
	return true;
}

bool WeaponManager::TryAttack(Vector2 pos)
{
	Weapon* currentWeapon = GetWeapon(curWeapon);
	if (currentWeapon == nullptr || !currentWeapon->CanAttack())
		return false;
	currentWeapon->Attack(pos);
	return true;
}
