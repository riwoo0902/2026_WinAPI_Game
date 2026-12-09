#pragma once
#include "Scene.h"

class WeaponTreeScene : public Scene
{
public:
	void Init() override;
	void OnUpdate() override;
	void OnRelease() override;
private:
	void InitWeaponMoveBtns();
	void InitExitBtn();
	void InitWeaponImage();
private:
	void MoveWeapon(int dir);
	WeaponType GetCurrentWeapon();
	void WeaponTreeExitBtn();
private:
	int weaponNumber = 0;
private:
	const Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	const int weaponMoveBtnDistance = 400;
};

