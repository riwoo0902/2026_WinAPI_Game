#pragma once
#include "Scene.h"
class YKJScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;
    void OnRelease() override;
private:
    void Refresh();
    void SpawnEnemies();
private:
    wstring m_goldText;
    wstring m_diaText;
    wstring m_resultText;
    EventHandle m_goldHandle = 0;
    EventHandle m_diaHandle = 0;
};
