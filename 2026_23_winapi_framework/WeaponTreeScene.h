#pragma once
#include "Scene.h"

class WeaponTreeScene : public Scene
{
public:
	void Init() override;
	void OnUpdate() override;
	void OnRelease() override;
};

