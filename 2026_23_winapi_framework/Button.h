#pragma once
#include "Object.h"
#include "IUIObject.h"
#include "Action.h"

class Button : public Object, public IUIObject
{
public:
	void Update() override;
public:
	void OnButtonClick();
public:
	Action OnEvent;
	bool isHover;
	bool isClick;
};

