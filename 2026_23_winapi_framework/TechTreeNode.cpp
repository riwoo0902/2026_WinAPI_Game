#include "pch.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"
#include "GDISelector.h"

// 칸 그림은 상태에 따라 세 가지 중 하나를 쓴다 (YKJResource에서 등록한 이름)
const wchar_t* const SLOT_BOUGHT_KEY = L"SlotBought";     // 이미 산 칸
const wchar_t* const SLOT_BUYABLE_KEY = L"SlotBuyable";   // 지금 살 수 있는 칸
const wchar_t* const SLOT_LOCKED_KEY = L"SlotLocked";     // 그 밖 (앞 칸을 안 샀거나 재화가 모자람)
const wchar_t* const SLOT_CHECK_KEY = L"SlotCheck";       // 산 칸에 붙이는 체크

// 칸 그림은 20x20이고 다른 그림들처럼 2배로 그려서 칸 크기는 40x40이다. 체크도 같은 배율로 그린다
const float SLOT_SCALE = 2.f;
const Vector2 NODE_SIZE = { 40, 40 };
const Vector2 CHECK_OFFSET = { 11, 11 };   // 칸 그림의 왼쪽 위에서 체크의 왼쪽 위까지 (그림 속 픽셀)
const Vector2 CHECK_SIZE = { 8, 7 };       // 체크 그림의 크기 (그림 속 픽셀)

// 아이콘은 칸 한가운데에 그린다 (칸 안에 이름은 쓰지 않는다)
const Vector2 ICON_OFFSET = { 0, 0 };
const Vector2 ICON_SIZE = { 32, 32 };
const Vector2 NAME_OFFSET_WITH_ICON = { 0, 32 };
const Vector2 NAME_SIZE_WITH_ICON = { 100, 28 };

// 평소에는 0이고, 마우스를 올린 칸만 1로 올려서 다른 칸보다 나중에 그려지게 한다
const int HOVER_ZORDER = 1;
// 마우스를 올린 칸은 그림 1픽셀(2배로 그리니 화면에서는 2픽셀)만큼 위로 올려 그린다
const float HOVER_LIFT = 1.f * SLOT_SCALE;

// 비용은 설명 판의 아랫줄에 재화마다 [아이콘 숫자] 로 나란히 쓴다
const float COST_GAP = 46.f;                // 노드 아래 끝에서 비용 줄 가운데까지
const float COST_ENTRY_WIDTH = 80.f;        // 재화 하나가 차지하는 가로 길이
const Vector2 COST_ICON_SIZE = { 24, 24 };
const float COST_TEXT_GAP = 4.f;            // 아이콘과 숫자 사이
const COLORREF COST_COLOR = RGB(255, 255, 255);
const COLORREF COST_LACK_COLOR = RGB(255, 120, 120);   // 재화가 모자라면 빨갛게

// CurrencyType 순서대로 비용 옆에 그리는 아이콘 (없는 키면 숫자만 쓴다)
const wchar_t* const COST_ICON_KEYS[static_cast<int>(CurrencyType::END)] = { L"GoldIcon", L"DiaIcon" };

// 살 때의 연출. 시간은 산 순간부터 잰다
const float BUY_PRESS_TIME = 0.1f;          // 여기까지는 눌린 것처럼 작게 그린다
const float BUY_POP_TIME = 0.15f;           // 여기까지는 산 칸 그림을 크게 그린다
const float BUY_END_TIME = 0.2f;            // 여기까지는 체크를 위에 그린다. 그 뒤로 연출이 끝난다
const float BUY_PRESS_SCALE = 0.85f;
const float BUY_POP_SCALE = 1.15f;
const float CHECK_LIFT = 2.f * SLOT_SCALE;  // 체크를 잠깐 올려 그리는 높이 (그림 2픽셀)

// 다음 칸이 나타나는 연출. 시간은 그 칸의 차례가 온 순간부터 잰다
const float APPEAR_DELAY = 0.1f;            // 가지마다 시작을 이만큼씩 늦춘다 (위에 있는 칸부터)
const float ENERGY_TIME = 0.4f;             // 구간 1 : 에너지가 선을 따라 달려가는 시간
const float POP_STEP_TIME = 0.05f;          // 구간 2 : 한 단계의 시간
const int POP_STEP_COUNT = 6;               // 구간 2의 단계 수 (0.05초 x 6 = 0.3초)
// 단계마다 칸을 그리는 배율. 작게 시작해서 크게 튀었다가 제 크기로 돌아온다
const float POP_SCALES[POP_STEP_COUNT] = { 0.3f, 0.8f, 1.3f, 1.15f, 0.95f, 1.f };

// 반짝이 : 칸 가운데에서 여섯 방향으로 밀려 나가는 작은 네모
const int SPARKLE_COUNT = 6;
const float SPARKLE_START_ANGLE = 30.f;     // 첫 번째 네모의 방향 (도)
const float SPARKLE_ANGLE_STEP = 60.f;      // 네모 사이의 각도
const float SPARKLE_START_DIST = 7.f;       // 0번째 단계에서 가운데와의 거리 (그림 픽셀)
const float SPARKLE_DIST_STEP = 4.f;        // 한 단계마다 멀어지는 거리
const int SPARKLE_SMALL_STEP = 4;           // 이 단계부터는 네모가 작아진다
const float SPARKLE_BIG_SIZE = 2.f;
const float SPARKLE_SMALL_SIZE = 1.f;
// 단계마다의 색. 밝게 시작해서 점점 어두워진다
const COLORREF SPARKLE_COLORS[POP_STEP_COUNT] =
{
	RGB(236, 240, 248), RGB(236, 240, 248), RGB(236, 240, 248),
	RGB(170, 180, 220), RGB(170, 180, 220),
	RGB(110, 120, 170),
};

std::unordered_set<wstring> TechTreeNode::s_upgradedKeys;

TechTreeNode::TechTreeNode()
	: m_evt(nullptr)
{

	Vector2 nodeSize = NODE_SIZE;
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
	// 마우스를 올린 칸은 그리는 순서를 뒤로 보낸다
	Button* btn = GetComponent<Button>();
	bool isHover = btn != nullptr && btn->isHover;
	SetZOrder(isHover ? HOVER_ZORDER : 0);

	// 사는 연출의 시간을 흘려보낸다
	if (m_isBuying)
	{
		m_buyTimer += fDT;
		if (m_buyTimer >= BUY_END_TIME)
			m_isBuying = false;
	}

	// 나타나는 연출의 시간을 흘려보내고, 다 끝나면 평소 상태로 바꾼다
	if (m_state == NodeState::Appearing)
	{
		m_appearTimer += fDT;
		if (m_appearTimer >= ENERGY_TIME + POP_STEP_TIME * POP_STEP_COUNT)
		{
			m_state = NodeState::Open;
			m_appearFrom = nullptr;
		}
	}
}

void TechTreeNode::Render(HDC hdc)
{
	// 나타나는 중인 칸은 그리는 방법이 달라서 따로 그린다
	if (m_state == NodeState::Appearing)
	{
		RenderAppear(hdc);
		return;
	}

	// 마우스가 올라가 있는 동안은 칸과 그 안의 그림을 조금 위에 그린다
	Vector2 pos = GetPos();
	Button* btn = GetComponent<Button>();
	if (btn != nullptr && btn->isHover)
		pos.y -= HOVER_LIFT;

	// 평소에는 1이고, 사는 연출 중에만 작아지거나 커진다
	float scale = GetBuyScale();

	// 상태에 맞는 칸 그림을 고른다. 아무 조건에도 안 맞으면 잠긴 칸
	// 방금 산 칸은 눌린 구간이 끝날 때까지 사기 전 그림(살 수 있는 칸)으로 둔다
	const wchar_t* slotKey = SLOT_LOCKED_KEY;
	if (IsBuyShown())
		slotKey = SLOT_BOUGHT_KEY;
	else if (m_isUpgrade || CanUpgrade())
		slotKey = SLOT_BUYABLE_KEY;

	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(slotKey), pos, GetSize() * scale);

	// 아직 열리지 않은 칸은 칸 그림만 보여 주고 내용은 숨긴다
	if (m_state == NodeState::Hint)
		return;

	// 산 칸에는 오른쪽 아래에 체크를 붙인다. 사는 연출 중에는 칸이 커졌다 돌아온 뒤에 붙인다
	bool showCheck = IsBuyShown() && (!m_isBuying || m_buyTimer >= BUY_POP_TIME);
	if (showCheck)
	{
		// 칸의 왼쪽 위에서 정해진 만큼 떨어진 곳이 체크의 왼쪽 위다
		// DrawTexture는 그림의 한가운데 위치를 받으니까 체크 크기의 절반을 더해 준다
		Vector2 slotLeftTop = pos - GetSize() / 2.f;
		Vector2 checkSize = CHECK_SIZE * SLOT_SCALE;
		Vector2 checkPos = slotLeftTop + CHECK_OFFSET * SLOT_SCALE + checkSize / 2.f;

		// 막 붙은 체크는 잠깐 위에 그렸다가 제자리에 둔다
		if (m_isBuying)
			checkPos.y -= CHECK_LIFT;

		Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(SLOT_CHECK_KEY), checkPos, checkSize);
	}

	// 이름과 가격은 TreeTooltip이 칸 위에 따로 그린다
	RenderIcon(hdc, pos, scale);
}

void TechTreeNode::RenderIcon(HDC hdc, Vector2 pos, float scale)
{
	if (m_texture == nullptr)
		return;

	// 평소에는 원래 색으로 그리고, 돈이 모자라서 아직 못 사는 칸만 흑백 복사본으로 그린다
	HDC texDC = m_texture->GetTextureDC();
	if (!m_isUpgrade && !CanUpgrade())
		texDC = m_texture->GetGrayDC();

	// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
	RECT rt = Utils::MakeRect(pos + ICON_OFFSET, ICON_SIZE * scale);
	::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
		texDC, 0, 0, m_texture->GetWidth(), m_texture->GetHeight(), RGB(255, 0, 255));
}

float TechTreeNode::GetBuyScale() const
{
	if (!m_isBuying)
		return 1.f;

	if (m_buyTimer < BUY_PRESS_TIME)
		return BUY_PRESS_SCALE;
	if (m_buyTimer < BUY_POP_TIME)
		return BUY_POP_SCALE;
	return 1.f;
}

bool TechTreeNode::IsBuyShown() const
{
	// 샀더라도 눌린 구간이 끝나기 전에는 아직 산 모습으로 그리지 않는다
	if (!m_isUpgrade)
		return false;
	if (m_isBuying && m_buyTimer < BUY_PRESS_TIME)
		return false;
	return true;
}

void TechTreeNode::RenderAppear(HDC hdc)
{
	// 구간 1 : 에너지가 선을 따라 오는 중이다. 선은 TreeLine이 그리고, 칸은 아직 그리지 않는다
	// (차례를 기다리는 동안은 타이머가 0보다 작아서 여기에 같이 걸린다)
	if (m_appearTimer < ENERGY_TIME)
		return;

	// 구간 2 : 지금 몇 번째 단계인지 (0 ~ 5)
	int step = (int)((m_appearTimer - ENERGY_TIME) / POP_STEP_TIME);
	if (step > POP_STEP_COUNT - 1)
		step = POP_STEP_COUNT - 1;

	float scale = POP_SCALES[step];

	const wchar_t* slotKey = SLOT_LOCKED_KEY;
	if (CanUpgrade())
		slotKey = SLOT_BUYABLE_KEY;

	// 크기에 배율을 곱해서 그리면 칸의 가운데를 기준으로 늘어나거나 줄어든다
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(slotKey), GetPos(), GetSize() * scale);
	RenderIcon(hdc, GetPos(), scale);

	RenderSparkle(hdc, step);
}

void TechTreeNode::RenderSparkle(HDC hdc, int step)
{
	// 단계가 지날수록 가운데에서 멀어지고, 뒤쪽 단계에서는 작아진다
	float dist = (SPARKLE_START_DIST + SPARKLE_DIST_STEP * step) * SLOT_SCALE;

	float size = SPARKLE_BIG_SIZE;
	if (step >= SPARKLE_SMALL_STEP)
		size = SPARKLE_SMALL_SIZE;
	size *= SLOT_SCALE;

	HBRUSH brush = ::CreateSolidBrush(SPARKLE_COLORS[step]);

	for (int i = 0; i < SPARKLE_COUNT; ++i)
	{
		// cos, sin은 각도를 라디안으로 받아서 도에 PI / 180을 곱해 바꾼다
		float angle = (SPARKLE_START_ANGLE + SPARKLE_ANGLE_STEP * i) * PI / 180.f;

		// 가운데에서 그 방향으로 dist만큼 떨어진 곳
		Vector2 pos = GetPos();
		pos.x += std::cos(angle) * dist;
		pos.y += std::sin(angle) * dist;

		RECT rt = Utils::MakeRect(pos, { size, size });
		::FillRect(hdc, &rt, brush);
	}

	// 만든 브러시는 다 쓰고 나서 지워 준다
	::DeleteObject(brush);
}

float TechTreeNode::GetLineRate(TechTreeNode* prev) const
{
	// 평소에는 선을 끝까지 그린다
	if (m_state != NodeState::Appearing)
		return 1.f;

	// 에너지가 출발한 칸에서 오는 선 : 구간 1 동안 0에서 1까지 늘어난다
	if (prev == m_appearFrom)
	{
		float rate = m_appearTimer / ENERGY_TIME;
		rate = std::max(rate, 0.f);
		rate = std::min(rate, 1.f);
		return rate;
	}

	// 다른 앞 칸에서 오는 선 : 칸이 나타나는 구간 2부터 한꺼번에 보인다
	if (m_appearTimer >= ENERGY_TIME)
		return 1.f;
	return 0.f;
}

void TechTreeNode::StartNextAppear()
{
	// 이번 구매로 새로 열리는 칸들을 모은다 (숨겨져 있었고, 앞 칸을 모두 산 칸)
	vector<TechTreeNode*> waits;
	for (TechTreeNode* next : m_nextNodes)
	{
		if (next->m_state == NodeState::Hidden && next->PrevComplete())
			waits.push_back(next);
	}

	// 남은 칸 중에서 가장 위에 있는 칸을 골라 차례대로 시작시킨다
	// 뒤에 고른 칸일수록 더 늦게 시작한다
	int order = 0;
	while (!waits.empty())
	{
		int top = 0;
		for (int i = 1; i < (int)waits.size(); ++i)
		{
			if (waits[i]->GetPos().y < waits[top]->GetPos().y)
				top = i;
		}

		++order;
		waits[top]->StartAppear(this, APPEAR_DELAY * order);
		waits.erase(waits.begin() + top);
	}
}

void TechTreeNode::StartAppear(TechTreeNode* from, float delay)
{
	m_state = NodeState::Appearing;
	m_appearFrom = from;
	// 타이머를 0보다 작게 시작해서, 0이 될 때까지가 기다리는 시간이 되게 한다
	m_appearTimer = -delay;

	// 숨겨져 있던 칸과 그 칸으로 오는 선을 켠다. 실제로 언제 보일지는 Render에서 타이머로 정한다
	SetActive(true);
	for (LineObject* line : m_inLines)
	{
		if (line != nullptr)
			line->SetActive(true);
	}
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
	// 칸 안에는 이름을 쓰지 않는다 (아이콘으로 구분하고, 이름은 마우스를 올리면 설명 판에 나온다)
	m_textRenderer->SetText(L"");
}

void TechTreeNode::SetTexture(Texture* texture)
{
	m_texture = texture;

	// 아이콘이 들어가면 이름은 아이콘 아래로 내린다
	if (m_texture != nullptr)
	{
		// 돈이 모자란 칸에서 쓸 흑백 아이콘을 미리 만들어 둔다 (같은 그림은 한 번만 만들어진다)
		m_texture->MakeGray();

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

	// 사는 연출을 시작하고, 이번에 열리는 다음 칸들을 나타나게 한다
	m_isBuying = true;
	m_buyTimer = 0.f;
	StartNextAppear();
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
	// 앞 노드를 모두 샀으면 보이고, 아니면 숨긴다 (회색 틀로 미리 보여 주지 않는다)
	if (PrevComplete())
		return NodeState::Open;

	return NodeState::Hidden;
}

void TechTreeNode::RefreshVisible()
{
	m_state = CalcState();

	bool visible = m_state != NodeState::Hidden;
	SetActive(visible);
	// 칸 안에는 이름을 쓰지 않는다 (아이콘으로 구분하고, 이름은 마우스를 올리면 설명 판에 나온다)
	m_textRenderer->SetText(L"");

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
	// 나타나는 연출이 끝나기 전에는 눌러도 반응하지 않는다
	if (m_state == NodeState::Appearing)
		return;

	if (CanUpgrade())
		Upgrade();
}
