#pragma once
#include "Component.h"
#include "Texture.h"

class Renderer : public Component
{
public:
	Renderer();
public:
	void SetTexture(Texture* texture);
	void Render(HDC hdc) override;
private:
	Texture* m_curTexture;
};

