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
	void SetAlpha(float alpha);
private:
	Texture* m_curTexture;
	float m_alpha;
};

