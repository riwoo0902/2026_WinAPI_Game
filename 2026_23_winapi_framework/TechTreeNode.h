#pragma once
#include "Object.h"

class TechTreeNode : public Object
{
public:
	TechTreeNode();

private:
	TechTreeState m_state;
};

