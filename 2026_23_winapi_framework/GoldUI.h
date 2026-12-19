#pragma once
#include "Object.h"
#include "IUIObject.h"

class Texture;

// 지금 가진 골드를 아이콘과 숫자로 보여 주는 UI
class GoldUI :
    public Object, public IUIObject
{
public:
    GoldUI();
    void Render(HDC hdc) override;
private:
    Texture* m_iconTex = nullptr;
    Texture* m_digitTex = nullptr;   // 0 ~ 9가 한 줄로 그려진 숫자 그림
};
