#include "pch.h"
#include "Background.h"
#include "Texture.h"

void Background::Render(HDC hdc)
{
	if (m_tex == nullptr)
	{
		Utils::DrawAlpha(hdc, GetPos(), GetSize(), m_color, m_alpha);
		return;
	}

	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());

	//// 배경은 투명 처리가 필요 없어서 그대로 복사
	//RECT rt = Utils::MakeRect(GetPos(), GetSize());
	//::StretchBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
	//	m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), SRCCOPY);
}
