#pragma once
#include "Object.h"

class UIManager
{
	DECLARE_SINGLE(UIManager);
private:
	void Update(HDC hdc);

private:
	vector<Object*> uiObjs;
};

