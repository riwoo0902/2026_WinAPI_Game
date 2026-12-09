#pragma once
#include "Scene.h"

class Texture;
class Renderer;
class UIObject;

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
	void InitWeaponSelectBtn();
	void InitWeaponDeSelectBtn();
	void InitWeaponTreeOpenBtn();
private:
	void WeaponImageUpdate();
private:
	void MoveWeapon(int dir);
	WeaponType GetCurrentWeapon();
	void WeaponTreeExit_Btn();
	void SelectWeapon();
	void WeaponTreeOpen();
	void SetActiveSelectBtn(bool active);
private:
	int weaponIndex = 1;
	map<WeaponType, Texture*> _weaponTextures;
	Renderer* weaponImageRender;
	UIObject* selectBtn;
	UIObject* deselectBtn;
private:
	const Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	const int weaponMoveBtnDistance = 400;
};

