#pragma once
#include "Component.h"
#include "Texture.h"

class Renderer : public Component
{
public:
	Renderer();
public:
	void Render(HDC hdc) override;
public:
	void SetTexture(Texture* texture);
	void SetAlpha(BYTE alpha) { m_alpha = alpha; }	// 0 = 투명, 255 = 불투명
private:
	Texture* m_curTexture;
	BYTE m_alpha = 255;
};

