#pragma once
#include "Object.h"
#include "IUIObject.h"

class UIObject : public Object ,public IUIObject
{
public:
	UIObject(int priority);
public:
	int GetPriority() { return m_priority; }
private:
	int m_priority;
};

