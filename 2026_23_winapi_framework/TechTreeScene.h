#pragma once
#include "Scene.h"

struct TechNodeView
{
	Vector2 pos;
	wstring name;
	bool unlocked;
};

class TechTreeScene : public Scene
{
public:
	void Init() override;
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void InitBackGround();
	void InitExitBtn();
 	void InitNodes();

private:
	void TechTreeDragUpdate();
	void CameraZoomUpdate();
private:
	void TechTreeExitBtn();
private:
	Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	const float DrawSpeed = 50;
	const Vector2 CameraWorldSize = { 2000, 1500 };
};