#pragma once
#include "Component.h"
#include "Texture.h"

class TextureRenderer : public Component
{
public:
	void Render(HDC hdc) override;
public:
	void SetTexture(Texture* texture) { m_tex = texture; }
private:
	Texture* m_tex;
};

