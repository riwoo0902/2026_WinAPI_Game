#include "pch.h"
#include "Button.h"
#include "Object.h"
#include "SceneManager.h"

Button::~Button()
{
	OnEvent.Clear();
}

void Button::Update()
{
	Object* owner = GetOwner();
	Vector2 mouse = Input::GetMousePos();

	// UIObject가 아닌 오브젝트는 카메라를 따라 그려지니, 마우스 위치도 카메라 기준으로 바꿔서 본다
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (!owner->IsUIObject() && scene != nullptr)
	{
		mouse.x = (mouse.x + scene->cameraPos.x) / scene->cameraZoom.x;
		mouse.y = (mouse.y + scene->cameraPos.y) / scene->cameraZoom.y;
	}

	isHover = Math::InBox(owner->GetPos(), owner->GetSize(), mouse);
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
