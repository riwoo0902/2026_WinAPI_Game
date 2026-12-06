#pragma once
#include "Scene.h"

class MenuScene : public Scene
{

public:
	void Init() override;
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	void InitTechTreBtn();
	void InitWeaponBtn();
	void InitBattleBtn();
private:
	void TechTreeBtn();
	void WeaponBtn();
	void BattleBtn();
private:
	Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
};

