#include "pch.h"
#include "Renderer.h"
#include "Object.h"

Renderer::Renderer()
	: m_curTexture(nullptr)
{

}

void Renderer::SetTexture(Texture* texture)
{
	m_curTexture = texture;
}

void Renderer::Render(HDC hdc)
{
	if (m_curTexture == nullptr) return;
	Object* obj = GetOwner();
	Vector2 pos = obj->GetPos();
	Vector2 size = obj->GetSize();
	if (m_alpha >= 255)
		Utils::DrawTexture(hdc, m_curTexture, pos, size);
	else
		Utils::DrawTextureAlpha(hdc, m_curTexture, pos, size, m_alpha);
}