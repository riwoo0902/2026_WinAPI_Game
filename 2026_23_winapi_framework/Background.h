#pragma once
#include "Object.h"
#include "IUIObject.h"

class Background :
    public Object, public IUIObject
{
public:
    void Render(HDC hdc) override;
public:
    void SetColor(COLORREF color) { m_color = color; }
private:
    COLORREF m_color = RGB(0, 0, 0);
};
