#include "pch.h"
#include "Button.h"
#include "Object.h"

Button::~Button()
{
	OnEvent.Clear();
}

void Button::Update()
{
	Object* owner = GetOwner();
	isHover = Math::InBox(owner->GetPos(), owner->GetSize(), Input::GetMousePos());
	if (isHover && Input::GetKeyDown(Key::LBUTTON))
	{
		isClick = true;
	}
	else if (Input::GetKeyUp(Key::LBUTTON))
	{
		if (isHover && isClick)
			OnButtonClick();
		isClick = false;
	}
}

void Button::OnButtonClick()
{
	OnEvent.Raise({});
}
