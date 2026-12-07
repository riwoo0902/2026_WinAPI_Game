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

void Renderer::SetAlpha(float alpha)
{
	m_alpha = alpha;
}

void Renderer::Render(HDC hdc)
{
	if (m_curTexture == nullptr) return;
	Object* obj = GetOwner();
	Vector2 pos = obj->GetPos();
	Vector2 size = obj->GetSize();
	Utils::DrawTextureAlpha(hdc, m_curTexture, pos, size, m_alpha);
}