#include "pch.h"
#include "TextComponent.h"
#include "Object.h"

void TextComponent::Render(HDC hdc)
{
	Utils::DrawTextBox(hdc, GetOwner()->GetPos(), GetOwner()->GetSize(), m_text);
}

void TextComponent::SetText(wstring text)
{
	m_text = text;
}
