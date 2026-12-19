#include "pch.h"
#include "TreeTooltip.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "CurrencyManager.h"
#include "SceneManager.h"
#include "Scene.h"

// 설명창 그림(tooltip_panel.bmp)의 크기. 다른 그림들처럼 2배로 키워서 그린다
const int PANEL_SCALE = 2;
const int PANEL_WIDTH = 96;
const int PANEL_HEIGHT = 32;
const int BORDER_HEIGHT = 4;          // 그림 맨 위의 테두리 줄 수

// 아래는 모두 확대하기 전 픽셀 기준
const float NODE_GAP = 4.f;           // 칸과 설명창 사이의 간격
const float MIN_HEIGHT = 4.f;         // 접혀 있을 때의 높이 (위 테두리만 보인다)
const float MAX_HEIGHT = 32.f;        // 다 펼쳐졌을 때의 높이

const float OPEN_TIME = 0.15f;        // 펼쳐지는 데 걸리는 시간
const float CLOSE_TIME = 0.15f;       // 접히는 데 걸리는 시간

// 글자와 가격의 위치. 다 펼쳐진 설명창의 위 끝에서 잰 거리 (화면 픽셀)
const float NAME_Y = 20.f;            // 이름 줄의 가운데
const float COST_Y = 43.f;            // 가격 줄의 가운데
const float NAME_ONLY_Y = 31.f;       // 이미 산 칸은 이름만 한가운데에 쓴다
const float LINE_HEIGHT = 24.f;       // 한 줄의 높이
const COLORREF TEXT_COLOR = RGB(255, 255, 255);
const COLORREF LACK_COLOR = RGB(255, 120, 120);   // 재화가 모자라면 빨갛게

// 가격 줄 : [동전 그림] 숫자
const float COST_ENTRY_WIDTH = 80.f;  // 재화 하나가 차지하는 가로
const Vector2 COST_ICON_SIZE = { 20, 20 };
const float COST_TEXT_GAP = 4.f;      // 동전 그림과 숫자 사이
// CurrencyType 순서대로 쓰는 동전 그림 (없는 키면 숫자만 쓴다)
const wchar_t* const COST_ICON_KEYS[(int)CurrencyType::END] = { L"GoldIcon", L"DiaIcon" };

// 아래쪽 버튼이나 다른 UI보다 위에 그려지게 한다
const int TOOLTIP_ZORDER = 10;

TreeTooltip::TreeTooltip()
{
	SetZOrder(TOOLTIP_ZORDER);
}

void TreeTooltip::SetNodes(const vector<TechTreeNode*>& nodes)
{
	m_nodes = nodes;
}

void TreeTooltip::Update()
{
	TechTreeNode* hover = FindHoverNode();

	// 1. 마우스가 칸 위에 있다 : 펼친다
	if (hover != nullptr)
	{
		// 다른 칸으로 옮겨 갔거나 접히던 중이면 처음(접힌 상태)부터 다시 펼친다
		if (hover != m_target || m_isClosing)
		{
			m_target = hover;
			m_isClosing = false;
			m_timer = 0.f;
		}

		m_timer += fDT;

		// 진행률(0 ~ 1). 시간이 넘어가도 1에서 멈춘다
		float rate = std::min(m_timer / OPEN_TIME, 1.f);
		// 처음에는 빠르고 끝에서 느려지게 바꾼 값
		float ease = 1.f - (1.f - rate) * (1.f - rate);

		m_height = MIN_HEIGHT + (MAX_HEIGHT - MIN_HEIGHT) * ease;
		return;
	}

	// 2. 마우스가 칸에서 나갔다 : 떠 있던 설명창을 접는다
	if (m_target == nullptr)
		return;

	if (!m_isClosing)
	{
		m_isClosing = true;
		m_timer = 0.f;
		m_closeStartHeight = m_height;
	}

	m_timer += fDT;

	float rate = std::min(m_timer / CLOSE_TIME, 1.f);
	// 접히기 시작한 높이에서 가장 낮은 높이까지 일정한 속도로 줄인다
	m_height = m_closeStartHeight + (MIN_HEIGHT - m_closeStartHeight) * rate;

	// 다 접혔으면 사라진다
	if (rate >= 1.f)
	{
		m_target = nullptr;
		m_isClosing = false;
	}
}

TechTreeNode* TreeTooltip::FindHoverNode()
{
	for (TechTreeNode* node : m_nodes)
	{
		// 안 보이는 칸과 아직 내용이 숨겨진 회색 칸은 설명창을 띄우지 않는다
		if (!node->IsActive() || node->GetState() != NodeState::Open)
			continue;

		Button* btn = node->GetComponent<Button>();
		if (btn != nullptr && btn->isHover)
			return node;
	}
	return nullptr;
}

void TreeTooltip::Render(HDC hdc)
{
	if (m_target == nullptr)
		return;

	// 칸은 카메라를 따라 움직이고 설명창은 화면에 고정된 오브젝트라서
	// 칸의 위치에서 카메라 위치를 빼 화면에서의 위치로 바꾼다
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Vector2 nodePos = m_target->GetPos() - scene->cameraPos;
	float nodeHalfHeight = m_target->GetSize().y / 2.f;

	int width = PANEL_WIDTH * PANEL_SCALE;
	int fullHeight = PANEL_HEIGHT * PANEL_SCALE;
	int gap = (int)NODE_GAP * PANEL_SCALE;

	// 가로는 칸의 가운데에 맞추고, 화면 밖으로 나가면 안으로 밀어 넣는다
	int left = (int)nodePos.x - width / 2;
	if (left < 0)
		left = 0;
	if (left + width > WINDOW_WIDTH)
		left = WINDOW_WIDTH - width;

	// 바닥선 : 설명창의 아래 끝. 칸의 위 끝에서 간격만큼 떨어진 곳에 고정한다
	int bottom = (int)(nodePos.y - nodeHalfHeight) - gap;
	// 위쪽 자리가 모자라면 칸 아래에 띄운다
	if (bottom - fullHeight < 0)
		bottom = (int)(nodePos.y + nodeHalfHeight) + gap + fullHeight;

	// 그림의 줄 단위로 잘라 그리기 때문에 높이는 정수로 쓴다
	int height = (int)m_height;

	RenderPanel(hdc, left, bottom, height);

	// 글자는 다 펼쳐졌을 때의 자리에 그리되, 지금 드러난 몸통 밖으로는 안 보여야 한다
	// 그래서 그릴 수 있는 범위를 몸통으로 제한한다
	// SaveDC : 지금 그리기 상태를 저장 / IntersectClipRect : 이 사각형 안에만 그려지게 제한
	// RestoreDC : 저장한 상태로 되돌려서 다른 오브젝트는 제한 없이 그려지게 한다
	int bodyTop = bottom - (height - BORDER_HEIGHT) * PANEL_SCALE;

	::SaveDC(hdc);
	::IntersectClipRect(hdc, left, bodyTop, left + width, bottom);
	RenderInfo(hdc, left, bottom);
	::RestoreDC(hdc, -1);
}

void TreeTooltip::RenderPanel(HDC hdc, int left, int bottom, int height)
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"TooltipPanel");
	if (tex == nullptr)
		return;

	int width = PANEL_WIDTH * PANEL_SCALE;
	int top = bottom - height * PANEL_SCALE;   // 지금 보이는 설명창의 위 끝

	// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
	// 1. 위 테두리 : 그림의 맨 위 4줄을 설명창의 위 끝에 그린다
	::TransparentBlt(hdc, left, top, width, BORDER_HEIGHT * PANEL_SCALE,
		tex->GetTextureDC(), 0, 0, PANEL_WIDTH, BORDER_HEIGHT, RGB(255, 0, 255));

	// 2. 몸통 : 그림의 아래쪽에서 (보이는 높이 - 테두리)줄만큼을 테두리 바로 아래에 그린다
	// 아래 끝은 그대로 있고 위 테두리만 올라가서, 그 사이가 아래부터 드러난다
	int bodyHeight = height - BORDER_HEIGHT;
	if (bodyHeight <= 0)
		return;

	::TransparentBlt(hdc, left, top + BORDER_HEIGHT * PANEL_SCALE, width, bodyHeight * PANEL_SCALE,
		tex->GetTextureDC(), 0, PANEL_HEIGHT - bodyHeight, PANEL_WIDTH, bodyHeight, RGB(255, 0, 255));
}

void TreeTooltip::RenderInfo(HDC hdc, int left, int bottom)
{
	float width = (float)(PANEL_WIDTH * PANEL_SCALE);
	float fullTop = (float)(bottom - PANEL_HEIGHT * PANEL_SCALE);   // 다 펼쳐졌을 때의 위 끝
	float centerX = left + width / 2.f;

	// 이미 산 칸은 가격이 없으니 이름만 한가운데에 쓴다
	if (m_target->IsUpgrade())
	{
		Utils::DrawTextBox(hdc, { centerX, fullTop + NAME_ONLY_Y }, { width, LINE_HEIGHT },
			m_target->GetName(), TEXT_COLOR);
		return;
	}

	Utils::DrawTextBox(hdc, { centerX, fullTop + NAME_Y }, { width, LINE_HEIGHT },
		m_target->GetName(), TEXT_COLOR);

	RenderCost(hdc, centerX, fullTop + COST_Y);
}

void TreeTooltip::RenderCost(HDC hdc, float centerX, float y)
{
	int endCurrency = (int)CurrencyType::END;

	// 값이 있는 재화가 몇 종류인지 센다
	int entryCount = 0;
	for (int i = 0; i < endCurrency; ++i)
	{
		if (m_target->GetCost((CurrencyType)i) > 0)
			++entryCount;
	}

	// 가격 줄 전체가 설명창 가운데에 오도록 왼쪽 시작 위치를 잡는다
	float x = centerX - entryCount * COST_ENTRY_WIDTH / 2.f;

	for (int i = 0; i < endCurrency; ++i)
	{
		CurrencyType type = (CurrencyType)i;
		long long cost = m_target->GetCost(type);
		if (cost <= 0)
			continue;

		// 동전 그림이 있으면 그리고, 숫자는 그 오른쪽부터 쓴다
		Texture* icon = GET_SINGLE(ResourceManager)->GetTexture(COST_ICON_KEYS[i]);
		float textLeft = x;
		if (icon != nullptr)
		{
			Utils::DrawTexture(hdc, icon, { x + COST_ICON_SIZE.x / 2.f, y }, COST_ICON_SIZE);
			textLeft += COST_ICON_SIZE.x + COST_TEXT_GAP;
		}

		COLORREF color = TEXT_COLOR;
		if (!GET_SINGLE(CurrencyManager)->CanBuy(type, cost))
			color = LACK_COLOR;

		float textWidth = x + COST_ENTRY_WIDTH - textLeft;
		Utils::DrawTextBox(hdc, { textLeft + textWidth / 2.f, y }, { textWidth, LINE_HEIGHT },
			std::to_wstring(cost), color, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

		x += COST_ENTRY_WIDTH;
	}
}
