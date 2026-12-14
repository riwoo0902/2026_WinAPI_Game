#include "pch.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"

TechTreeNode::TechTreeNode()
	: m_evt(nullptr)
{

	Vector2 nodeSize = { 100, 100 };
	SetSize(nodeSize);

	Button* btn = AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { ClickBtn();});

	m_frameRenderer = AddComponent<Renderer>();
	Texture* frameTexture = GET_SINGLE(ResourceManager)->GetTexture(L"TreeNodeFrame");
	m_frameRenderer->SetTexture(frameTexture);

	m_textRenderer = AddComponent<TextComponent>();
	m_textRenderer->SetOffset({ 0, 0 });
	m_textRenderer->SetSize(nodeSize);
	m_textRenderer->SetZOrder(1);

}

void TechTreeNode::Update()
{

}

void TechTreeNode::Render(HDC hdc)
{
	
}

void TechTreeNode::SetUpgradeEvt(Event evt)
{
	m_evt = evt;
}

void TechTreeNode::SetData(wstring name)
{
	m_textRenderer->SetText(name);
}

void TechTreeNode::SetTexture(Texture* texture)
{
	m_texture = texture;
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
	if (m_evt)
		m_evt();
	m_evt = nullptr;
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
