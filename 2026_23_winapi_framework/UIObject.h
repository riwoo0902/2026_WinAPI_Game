#pragma once
#include "Object.h"
#include "IUIObject.h"

class UIObject : public Object, public IUIObject
{
public:
	UIObject();
	~UIObject() override;
};

