#pragma once
#include "Scene.h"
class Texture;

class TitleScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;

private:
    void InitGameTitleImage();
    void InitStartButton();
private:
    void TestUpdate();
private:
    void GameStart();
private:
    Texture* m_titleTexture;
    Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
};

