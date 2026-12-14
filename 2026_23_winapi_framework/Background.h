#pragma once
#include "Object.h"
#include "IUIObject.h"

class Texture;
class Background :
    public Object, public IUIObject
{
public:
    void Render(HDC hdc) override;
public:
    void SetColor(COLORREF color) { m_color = color; }
    void SetAlpha(BYTE alpha) { m_alpha = alpha; }   // 색으로 칠할 때의 불투명도 (255면 완전히 덮음)
    void SetTexture(Texture* tex) { m_tex = tex; }
private:
    COLORREF m_color = RGB(0, 0, 0);
    BYTE m_alpha = 255;
    Texture* m_tex = nullptr;
};
