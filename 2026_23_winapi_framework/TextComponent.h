#pragma once
#include "Component.h"

class TextComponent : public Component
{
public:
	void Render(HDC hdc) override;
public:
	void SetText(wstring text);
private:
	wstring m_text;
};

