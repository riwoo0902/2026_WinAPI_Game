#pragma once
#include "Component.h"

class Texture;
// 마우스가 버튼 위에 있으면 그림을 바꿔 주는 컴포넌트
// 같은 오브젝트에 Button과 Renderer가 붙어 있어야 한다
class HoverButton : public Component
{
public:
	void Update() override;
public:
	void SetTextures(Texture* normalTex, Texture* hoverTex);
private:
	Texture* m_normalTex = nullptr;
	Texture* m_hoverTex = nullptr;
};
