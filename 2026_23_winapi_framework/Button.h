#pragma once
#include "Component.h"
#include "IUIObject.h"
#include "Action.h"

class Button : public Component, public IUIObject
{
public:
	~Button() override;
public:
	void Update() override;
private:
	void OnButtonClick();
public:
	Action<ButtonEvt> OnEvent;
	bool isHover = false;
private:
	bool isClick = false; 
};



