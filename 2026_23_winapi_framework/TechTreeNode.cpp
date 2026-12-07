#include "pch.h"
#include "TechTreeNode.h"
#include "Button.h"

TechTreeNode::TechTreeNode()
{
	
}

void TechTreeNode::Update()
{

}

void TechTreeNode::Render(HDC hdc)
{

}

bool TechTreeNode::CanUpgrade()
{
	return false;
}

void TechTreeNode::Upgrade()
{
	m_isUpgrade = true;
}

bool TechTreeNode::IsUpgrade()
{
	return m_isUpgrade;
}

void TechTreeNode::ClickBtn()
{
	if (CanUpgrade())
		Upgrade();
}
