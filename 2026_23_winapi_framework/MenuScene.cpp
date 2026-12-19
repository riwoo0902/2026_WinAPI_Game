#include "pch.h"
#include "MenuScene.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "UIObject.h"
#include "SceneManager.h"
#include "NodeInits.h"
#include "WeaponSlot.h"
#include "TechTreeNode.h"
#include "CurrencyManager.h"
#include "TreeTooltip.h"
#include "GoldUI.h"

// 가장 바깥 노드에서 이만큼 더 끌어서 볼 수 있다 (노드 반 크기 + 비용 글씨 + 여백)
const float TREE_VIEW_MARGIN = 150.f;
// 위에서 구한 범위를 상하좌우로 이만큼씩 더 넓힌다
const float TREE_EXTRA_SPACE = 500.f;

// 화면 아래의 어두운 띠. 무기 버튼, 골드, 시작 버튼을 이 위에 한 줄로 놓는다
// 여기 놓는 그림은 모두 스킬 트리의 칸처럼 2배로 키운 크기라서 픽셀 한 칸의 크기가 화면 전체에서 같다
const Vector2 BAR_SIZE = { WINDOW_WIDTH, 64 };
const Vector2 BAR_POS = { WINDOW_WIDTH / 2, WINDOW_HEIGHT - 32 };
const int BAR_ZORDER = -1;              // 같은 UI 층의 버튼들보다 먼저(뒤에) 그려지게 한다
const BYTE BAR_ALPHA = 215;             // 띠의 진하기. 뒤의 스킬 트리가 살짝 비친다 (255면 완전히 덮는다)
const float BAR_ITEM_Y = 688;           // 띠 위에 놓는 것들의 세로 위치 (띠의 한가운데)

const Vector2 BATTLE_BTN_POS = { WINDOW_WIDTH - 80, BAR_ITEM_Y };
const Vector2 BATTLE_BTN_SIZE = { 112, 40 };     // 그림 56 x 20 의 2배
const Vector2 SLOT_SIZE = { 40, 40 };            // 스킬 트리의 칸과 같은 크기
const float SLOT_Y = BAR_ITEM_Y;
const Vector2 GOLD_POS = { WINDOW_WIDTH / 2 - 30, BAR_ITEM_Y };

void MenuScene::Init()
{
	InitBackGround();
	InitTechTree();
	InitBottomBar();
	InitBattleBtn();
	InitWeaponSlots();

	m_isDragging = false;
}

void MenuScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::F2))
		GET_SINGLE(SceneManager)->LoadScene(L"LRW");

	// 테스트용 : F3을 누르면 골드 50
	if (GET_KEYDOWN(Key::F3))
		GET_SINGLE(CurrencyManager)->Add(CurrencyType::Gold, 500);

	TechTreeDragUpdate();
}

void MenuScene::OnRelease()
{
	m_buttons.clear();
	m_isDragging = false;
}

#pragma region Init

void MenuScene::InitBackGround()
{
	// UIObject라서 카메라를 끌어도 배경은 제자리에 있고, 노드와 선만 움직인다
	UIObject* backGround = AddObject<UIObject>(Layer::BackGround);
	backGround->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	backGround->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });

	Renderer* renderer = backGround->AddComponent<Renderer>();
	renderer->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"TreeBackGround"));
}

void MenuScene::InitTechTree()
{
	vector<TechTreeNode*> nodes = NodeInits::InitTechTreeNodes(this);
	for (TechTreeNode* node : nodes)
		m_buttons.push_back(node->GetComponent<Button>());

	// 마우스를 올린 칸의 이름과 가격을 보여 주는 설명창
	TreeTooltip* tooltip = AddObject<TreeTooltip>(Layer::UI);
	tooltip->SetNodes(nodes);

	// 처음 보이는 화면(카메라 0, 0)과 모든 노드가 들어가도록 카메라 범위를 잡는다
	m_camMin = { 0, 0 };
	m_camMax = { 0, 0 };
	for (TechTreeNode* node : nodes)
	{
		Vector2 pos = node->GetPos();
		m_camMin.x = std::min(m_camMin.x, pos.x - TREE_VIEW_MARGIN);
		m_camMin.y = std::min(m_camMin.y, pos.y - TREE_VIEW_MARGIN);
		m_camMax.x = std::max(m_camMax.x, pos.x + TREE_VIEW_MARGIN - WINDOW_WIDTH);
		m_camMax.y = std::max(m_camMax.y, pos.y + TREE_VIEW_MARGIN - WINDOW_HEIGHT);
	}

	Vector2 extra = { TREE_EXTRA_SPACE, TREE_EXTRA_SPACE };
	m_camMin = m_camMin - extra;
	m_camMax = m_camMax + extra;
}

void MenuScene::InitBottomBar()
{
	// 띠는 작은 그림 한 장을 화면 가로 길이만큼 늘려서 그린다
	UIObject* bar = AddObject<UIObject>(Layer::UI);
	bar->SetSize(BAR_SIZE);
	bar->SetPos(BAR_POS);
	bar->SetZOrder(BAR_ZORDER);

	Renderer* barRender = bar->AddComponent<Renderer>();
	barRender->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"MenuBar"));
	barRender->SetAlpha(BAR_ALPHA);

	// 지금 가진 골드. 스킬을 살 때 얼마가 있는지 볼 수 있게 띠 가운데에 둔다
	GoldUI* goldUI = AddObject<GoldUI>(Layer::UI);
	goldUI->SetPos(GOLD_POS);
}

void MenuScene::InitBattleBtn()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::UI);
	startBtn->SetSize(BATTLE_BTN_SIZE);
	startBtn->SetPos(BATTLE_BTN_POS);

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { BattleBtn(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	btnRender->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"MenuStartBtn"));

	m_buttons.push_back(btn);
}

void MenuScene::InitWeaponSlots()
{
	struct SlotInfo
	{
		WeaponType type;
		const wchar_t* textureKey;
		float x;
	};

	// 띠의 왼쪽에 4개를 나란히 놓는다
	const SlotInfo slots[] =
	{
		{ WeaponType::Sword,     L"IconWeaponSword",     44 },
		{ WeaponType::Lightning, L"IconWeaponLightning", 92 },
		{ WeaponType::Gas,       L"IconWeaponGas",       140 },
		{ WeaponType::Turret,    L"IconWeaponTurret",    188 },
	};

	for (const SlotInfo& info : slots)
	{
		WeaponSlot* slot = AddObject<WeaponSlot>(Layer::UI);
		slot->SetSize(SLOT_SIZE);
		slot->SetPos({ info.x, SLOT_Y });
		slot->SetWeapon(info.type, GET_SINGLE(ResourceManager)->GetTexture(info.textureKey));

		m_buttons.push_back(slot->GetComponent<Button>());
	}
}

#pragma endregion

#pragma region Update

void MenuScene::TechTreeDragUpdate()
{
	// 버튼 위에서 누른 건 클릭이니까 끌지 않는다
	if (Input::GetKeyDown(Key::LBUTTON))
		m_isDragging = !IsMouseOnButton();
	if (Input::GetKeyUp(Key::LBUTTON))
		m_isDragging = false;

	if (!m_isDragging || !Input::GetKey(Key::LBUTTON))
		return;

	// 마우스를 끈 만큼 테크트리가 따라오도록 카메라는 반대로 움직인다
	cameraPos -= Input::GetMouseDelta();

	// 카메라가 노드가 있는 곳 밖으로 너무 멀리 나가지 않게 막는다
	Vector2 camSize = m_camMax - m_camMin;
	cameraPos = Math::BoxClamp(m_camMin + camSize / 2, camSize, cameraPos);
}

bool MenuScene::IsMouseOnButton()
{
	// 버튼은 OnUpdate보다 먼저 업데이트되니 isHover는 이번 프레임 값이다
	// 숨겨진 노드는 업데이트되지 않아 isHover가 예전 값일 수 있어서 보이는 것만 본다
	for (Button* btn : m_buttons)
	{
		if (btn->GetOwner()->IsActive() && btn->isHover)
			return true;
	}
	return false;
}

#pragma endregion

void MenuScene::BattleBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
}
