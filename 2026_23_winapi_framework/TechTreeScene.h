#pragma once
#include "Scene.h"

class TechTreeScene : public Scene
{

public:
	void Init() override;
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
};
