#include "pch.h"
#include "HoverButton.h"
#include "Object.h"
#include "Button.h"
#include "Renderer.h"

void HoverButton::Update()
{
	Button* btn = GetOwner()->GetComponent<Button>();
	Renderer* renderer = GetOwner()->GetComponent<Renderer>();
	if (btn == nullptr || renderer == nullptr)
		return;

	// 마우스가 올라와 있는지는 Button이 이미 계산해 둔 값을 쓴다
	if (btn->isHover)
		renderer->SetTexture(m_hoverTex);
	else
		renderer->SetTexture(m_normalTex);
}

void HoverButton::SetTextures(Texture* normalTex, Texture* hoverTex)
{
	m_normalTex = normalTex;
	m_hoverTex = hoverTex;
}
