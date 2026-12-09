#include "pch.h"
#include "LrwResource.h"
#include "ResourceManager.h"

void LrwResource::LoadResource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"TechTreeBackGround", L"Texture\\TechTree\\TechTreeBackGround.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"TreeNodeFrame", L"Texture\\Tree\\TreeNodeFrame.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"SwordSpin", L"Texture\\SwordSpin.bmp");



#pragma region Weapon

	GET_SINGLE(ResourceManager)->LoadTexture(L"SwordWeapon", L"Texture\\Weapons\\SwordWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"LightningWeapon", L"Texture\\Weapons\\LightningWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"GasWeapon", L"Texture\\Weapons\\GasWeapon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TurretWeapon", L"Texture\\Weapons\\TurretWeapon.bmp");

#pragma endregion


}
