#pragma once
#include "Scene.h"

class MenuScene : public Scene
{

public:
	void Init() override;
	void OnUpdate() override;
	void OnRender(HDC hdc) override;

};

