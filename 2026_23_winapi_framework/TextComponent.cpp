#include "pch.h"
#include "TextComponent.h"
#include "Object.h"

void TextComponent::Render(HDC hdc)
{
	Utils::DrawTextBox(hdc, GetOwner()->GetPos() + m_offset, m_size, m_text);
}

void TextComponent::SetText(wstring text)
{
	m_text = text;
}

void TextComponent::SetOffset(Vector2 offset)
{
	m_offset = offset;
}

void TextComponent::SetSize(Vector2 size)
{
	m_size = size;
}
