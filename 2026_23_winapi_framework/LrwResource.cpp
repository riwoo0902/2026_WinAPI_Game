#include "pch.h"
#include "LrwResource.h"
#include "ResourceManager.h"

void LrwResource::LoadResource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"TechTreeBackGround", L"Texture\\TechTree\\TechTreeBackGround.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"TreeNodeFrame", L"Texture\\Tree\\TreeNodeFrame.bmp");


#pragma region Weapon

	GET_SINGLE(ResourceManager)->LoadTexture(L"SwordWeapon", L"Texture\\Weapons\\SwordWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"LightningWeapon", L"Texture\\Weapons\\LightningWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"GasWeapon", L"Texture\\Weapons\\GasWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TurretWeapon", L"Texture\\Weapons\\TurretWeapon.bmp");

#pragma endregion
	
#pragma region WeaponTree

	GET_SINGLE(ResourceManager)->LoadTexture(L"LeftBtn", L"Texture\\WeaponTree\\LeftBtn.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"RightBtn", L"Texture\\WeaponTree\\RightBtn.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"WeaponSelectBtn", L"Texture\\WeaponTree\\WeaponSelectBtn.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"WeaponDeselectBtn", L"Texture\\WeaponTree\\WeaponDeselectBtn.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"WeaponTreeOpenBtn", L"Texture\\WeaponTree\\WeaponTreeOpenBtn.bmp");

#pragma region Weapon Effect

	GET_SINGLE(ResourceManager)->LoadTexture(L"SwordSpin", L"Texture\\SwordSpin.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"LightningEffect", L"Texture\\Weapons\\Effect\\LightningEffect.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"GasCloud", L"Texture\\Weapons\\Effect\\GasCloud.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Turret", L"Texture\\Weapons\\Turret\\Turret.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TurretMine", L"Texture\\Weapons\\Turret\\TurretMine.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TurretBullet", L"Texture\\Weapons\\Turret\\TurretBullet.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"MineExplosion", L"Texture\\Weapons\\Turret\\MineExplosion.bmp");

#pragma endregion

#pragma endregion


}
