#pragma once
#include "Scene.h"

class LrwScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;
    void OnRelease() override;
};

