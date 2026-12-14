#include "pch.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"

std::unordered_set<wstring> TechTreeNode::s_upgradedKeys;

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

void TechTreeNode::SetKey(const wstring& key)
{
	m_key = key;
	m_isUpgrade = s_upgradedKeys.contains(key);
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

void TechTreeNode::AddPrevNode(TechTreeNode* prev, LineObject* line)
{
	m_prevNodes.push_back(prev);
	prev->m_nextNodes.push_back(this);
	if (line != nullptr)
		m_inLines.push_back(line);
}

void TechTreeNode::SetCost(CurrencyType type, long long cost)
{
	m_costs[static_cast<int>(type)] = cost;
}

bool TechTreeNode::CanUpgrade()
{
	// 한 번 업그레이드한 노드는 다시 못 한다
	if (m_isUpgrade)
		return false;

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
	// CanUpgrade에서 모든 재화가 충분한지 먼저 봤으니 여기서는 빼기만 한다
	int endCurrency = static_cast<int>(CurrencyType::END);
	for (int i = 0; i < endCurrency; ++i)
	{
		if (m_costs[i] > 0)
			GET_SINGLE(CurrencyManager)->Spend(static_cast<CurrencyType>(i), m_costs[i]);
	}

	m_isUpgrade = true;
	if (!m_key.empty())
		s_upgradedKeys.insert(m_key);

	if (m_evt)
		m_evt();
	m_evt = nullptr;

	// 이 노드가 열어 주는 다음 노드들을 다시 확인한다
	for (TechTreeNode* next : m_nextNodes)
		next->RefreshVisible();
}

bool TechTreeNode::PrevComplete()
{
	for (TechTreeNode* prev : m_prevNodes)
	{
		if (!prev->IsUpgrade())
			return false;
	}
	return true;
}

bool TechTreeNode::IsUpgrade()
{
	return m_isUpgrade;
}

void TechTreeNode::RefreshVisible()
{
	bool visible = PrevComplete();
	SetActive(visible);
	for (LineObject* line : m_inLines)
		line->SetActive(visible);
}

void TechTreeNode::ClickBtn()
{
	if (CanUpgrade())
		Upgrade();
}
