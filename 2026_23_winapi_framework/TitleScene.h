#pragma once
#include "Scene.h"
class TitleScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;

private:
    void InitStartButton();
private:
    void TestUpdate();
private:
    void GameStart();
};

