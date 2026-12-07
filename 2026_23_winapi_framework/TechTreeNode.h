#pragma once
#include "Object.h"

class TechTreeNode : public Object
{
public:
	TechTreeNode();
public:
	void Update() override;
	void Render(HDC hdc) override;
private:
	TechTreeState m_state;
};

