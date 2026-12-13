#pragma once
#include "Component.h"

class TextComponent : public Component
{
public:
	void Render(HDC hdc) override;
public:
	void SetText(wstring text);
	void SetOffset(Vector2 offset);
	void SetSize(Vector2 size);
private:
	Vector2 m_offset;
	Vector2 m_size;
	wstring m_text;
};

