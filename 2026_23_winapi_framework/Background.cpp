#include "pch.h"
#include "Background.h"

void Background::Render(HDC hdc)
{
	Utils::DrawAlpha(hdc, GetPos(), GetSize(), m_color, 255);
}
