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

void TechTreeNode::SetData(wstring name)
{
	m_name = name;
}

void TechTreeNode::SetPrevNodes(vector<TechTreeNode*> prevNodes)
{
	m_prevNodes = prevNodes;
}

void TechTreeNode::SetCost(CurrencyType type, long long cost)
{
	m_costs[static_cast<int>(type)] = cost;
}

bool TechTreeNode::CanUpgrade()
{
	if (!PrevComplete())
		return false;

	int endCurrency = static_cast<int>(CurrencyType::END);

	for (int i = 0; i < endCurrency; ++i)
	{
		bool canBuy = GET_SINGLE(CurrencyManager)->CanBuy(
			static_cast<CurrencyType>(i), m_costs[i]);

		if (!canBuy)
			return false;
	}

	return true;
}

void TechTreeNode::Upgrade()
{
	m_isUpgrade = true;
}

bool TechTreeNode::PrevComplete()
{
	bool a = true;
	for (auto i : m_prevNodes)
	{
		if (!i->IsUpgrade())
		{
			a = false;
			break;
		}
	}
	return a;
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
