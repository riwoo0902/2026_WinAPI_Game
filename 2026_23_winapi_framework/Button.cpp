#include "pch.h"
#include "Button.h"

void Button::Update()
{
	isHover = Math::InBox(GetPos(), GetSize(), Input::GetMousePos());
	if (isHover && Input::GetKeyDown(Key::LBUTTON))
	{
		isClick = true;
	}
	if (Input::GetKeyUp(Key::LBUTTON))
	{
		if (isHover && isClick)
			OnButtonClick();
		isClick = false;
	}
}

void Button::OnButtonClick()
{
	OnEvent.Raise();
}
