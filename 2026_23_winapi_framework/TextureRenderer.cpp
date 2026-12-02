#include "pch.h"
#include "TextureRenderer.h"
#include "Object.h"


void TextureRenderer::Render(HDC hdc)
{
	Object* owner = GetOwner();
	Utils::DrawTexture(hdc, m_tex, owner->GetPos(), owner->GetSize());
}
