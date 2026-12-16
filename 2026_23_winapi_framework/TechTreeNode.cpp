#include "pch.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"
#include "GDISelector.h"

const COLORREF UPGRADE_TINT_COLOR = RGB(242, 180, 65);   // 업그레이드한 노드를 덮는 금색
const BYTE UPGRADE_TINT_ALPHA = 110;                      // 금색 덮개 진하기 (255가 불투명)

// 아직 열리지 않은 다음 노드는 틀 위를 회색으로 덮어서 내용 없이 보여 준다
const COLORREF HINT_TINT_COLOR = RGB(70, 70, 70);
const BYTE HINT_TINT_ALPHA = 215;

// 아이콘이 있으면 아이콘은 위쪽에, 이름은 아래쪽에 쓴다
const Vector2 ICON_OFFSET = { 0, -12 };
const Vector2 ICON_SIZE = { 56, 56 };
const Vector2 NAME_OFFSET_WITH_ICON = { 0, 32 };
const Vector2 NAME_SIZE_WITH_ICON = { 100, 28 };

const float COST_GAP = 16.f;                // 노드 아래 끝에서 비용 줄 가운데까지
const float COST_ENTRY_WIDTH = 80.f;        // 재화 하나가 차지하는 가로 길이
const Vector2 COST_ICON_SIZE = { 24, 24 };
const float COST_TEXT_GAP = 4.f;            // 아이콘과 숫자 사이
const COLORREF COST_COLOR = RGB(255, 255, 255);
const COLORREF COST_LACK_COLOR = RGB(255, 120, 120);   // 재화가 모자라면 빨갛게

// CurrencyType 순서대로 비용 옆에 그리는 아이콘 (없는 키면 숫자만 쓴다)
const wchar_t* const COST_ICON_KEYS[static_cast<int>(CurrencyType::END)] = { L"GoldIcon", L"DiaIcon" };

//static 변수로 업그래이드 데이터를 저장해 오브젝트가 사라져도 업그래이드가 남는다.
std::unordered_set<wstring> TechTreeNode::s_upgradedKeys;

TechTreeNode::TechTreeNode()
	: m_evt(nullptr)
{

	Vector2 nodeSize = { 100, 100 };
	SetSize(nodeSize);

	Button* btn = AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { ClickBtn();});

	// 테두리 그림은 Render에서 직접 그린다. 컴포넌트는 Render 뒤에 그려져서, 글씨가 금색 덮개 위로 올라온다
	m_frameTexture = GET_SINGLE(ResourceManager)->GetTexture(L"TreeNodeFrame");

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
	Utils::DrawTexture(hdc, m_frameTexture, GetPos(), GetSize());

	if (m_state == NodeState::Hint)
	{
		Utils::DrawAlpha(hdc, GetPos(), GetSize(), HINT_TINT_COLOR, HINT_TINT_ALPHA);
		return;
	}

	Utils::DrawTexture(hdc, m_texture, GetPos() + ICON_OFFSET, ICON_SIZE);

	if (!m_isUpgrade)
	{
		RenderCost(hdc);
		return;
	}

	// 업그레이드한 노드는 금색으로 덮고 금색 테두리를 두른다
	Utils::DrawAlpha(hdc, GetPos(), GetSize(), UPGRADE_TINT_COLOR, UPGRADE_TINT_ALPHA);

	GDISelector pen(hdc, PenType::TreeUpgrade);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), GetSize());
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
	m_name = name;
	m_textRenderer->SetText(m_state == NodeState::Hint ? L"" : m_name);
}

void TechTreeNode::SetTexture(Texture* texture)
{
	m_texture = texture;

	// 아이콘이 들어가면 이름은 아이콘 아래로 내린다
	if (m_texture != nullptr)
	{
		m_textRenderer->SetOffset(NAME_OFFSET_WITH_ICON);
		m_textRenderer->SetSize(NAME_SIZE_WITH_ICON);
	}
	else
	{
		m_textRenderer->SetOffset({ 0, 0 });
		m_textRenderer->SetSize(GetSize());
	}
}

void TechTreeNode::AddPrevNode(TechTreeNode* prev, LineObject* line)
{
	m_prevNodes.push_back(prev);
	prev->m_nextNodes.push_back(this);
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

	// 이 노드가 열어 주는 다음 노드는 열리고, 그 다음 노드는 회색 틀로 보이게 될 수 있어서 두 단계 다 다시 확인한다
	for (TechTreeNode* next : m_nextNodes)
	{
		next->RefreshVisible();
		for (TechTreeNode* nextNext : next->m_nextNodes)
			nextNext->RefreshVisible();
	}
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

NodeState TechTreeNode::CalcState()
{
	if (PrevComplete())
		return NodeState::Open;

	// 앞 노드 중 하나라도 열려 있으면(업그레이드는 아직이어도) 이 노드가 있다는 것만 보여 준다
	for (TechTreeNode* prev : m_prevNodes)
	{
		if (prev->PrevComplete())
			return NodeState::Hint;
	}

	return NodeState::Hidden;
}

void TechTreeNode::RefreshVisible()
{
	m_state = CalcState();

	bool visible = m_state != NodeState::Hidden;
	SetActive(visible);
	m_textRenderer->SetText(m_state == NodeState::Hint ? L"" : m_name);

	// 회색 틀로 이어지는 선은 회색으로 그린다
	PenType penType = m_state == NodeState::Hint ? PenType::TreeLineHint : PenType::TreeLine;
	HPEN pen = GET_SINGLE(ResourceManager)->GetPen(penType);
	for (size_t i = 0; i < m_inLines.size(); ++i)
	{
		LineObject* line = m_inLines[i];
		if (line == nullptr)
			continue;

		// 앞 노드가 아직 숨어 있으면 그 노드에서 오는 선도 숨긴다
		bool prevVisible = m_prevNodes[i]->CalcState() != NodeState::Hidden;
		line->SetActive(visible && prevVisible);
		line->SetPen(pen);
	}
}

void TechTreeNode::RenderCost(HDC hdc)
{
	int endCurrency = static_cast<int>(CurrencyType::END);

	int entryCount = 0;
	for (int i = 0; i < endCurrency; ++i)
	{
		if (m_costs[i] > 0)
			++entryCount;
	}
	if (entryCount == 0)
		return;

	// 비용 줄 전체를 노드 가운데에 맞춘다
	float y = GetPos().y + GetSize().y / 2.f + COST_GAP;
	float x = GetPos().x - entryCount * COST_ENTRY_WIDTH / 2.f;

	for (int i = 0; i < endCurrency; ++i)
	{
		if (m_costs[i] <= 0)
			continue;

		CurrencyType type = static_cast<CurrencyType>(i);
		Texture* icon = GET_SINGLE(ResourceManager)->GetTexture(COST_ICON_KEYS[i]);

		float textLeft = x;
		if (icon != nullptr)
		{
			Utils::DrawTexture(hdc, icon, { x + COST_ICON_SIZE.x / 2.f, y }, COST_ICON_SIZE);
			textLeft += COST_ICON_SIZE.x + COST_TEXT_GAP;
		}

		bool canBuy = GET_SINGLE(CurrencyManager)->CanBuy(type, m_costs[i]);
		float textWidth = x + COST_ENTRY_WIDTH - textLeft;
		Utils::DrawTextBox(hdc, { textLeft + textWidth / 2.f, y }, { textWidth, COST_ICON_SIZE.y },
			std::to_wstring(m_costs[i]), canBuy ? COST_COLOR : COST_LACK_COLOR,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		x += COST_ENTRY_WIDTH;
	}
}

void TechTreeNode::ClickBtn()
{
	if (CanUpgrade())
		Upgrade();
}
