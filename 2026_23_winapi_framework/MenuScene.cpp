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

// 가장 바깥 노드에서 이만큼 더 끌어서 볼 수 있다 (노드 반 크기 + 비용 글씨 + 여백)
const float TREE_VIEW_MARGIN = 150.f;
// 위에서 구한 범위를 상하좌우로 이만큼씩 더 넓힌다
const float TREE_EXTRA_SPACE = 500.f;

const Vector2 BATTLE_BTN_POS = { WINDOW_WIDTH / 2, 660 };
const Vector2 BATTLE_BTN_SIZE = { 200, 100 };

const Vector2 SLOT_SIZE = { 100, 100 };
const float SLOT_Y = 650;

void MenuScene::Init()
{
	InitBackGround();
	InitTechTree();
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
	renderer->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"TechTreeBackGround"));
}

void MenuScene::InitTechTree()
{
	vector<TechTreeNode*> nodes = NodeInits::InitTechTreeNodes(this);
	for (TechTreeNode* node : nodes)
		m_buttons.push_back(node->GetComponent<Button>());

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

void MenuScene::InitBattleBtn()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::UI);
	startBtn->SetSize(BATTLE_BTN_SIZE);
	startBtn->SetPos(BATTLE_BTN_POS);

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { BattleBtn(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	btnRender->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"StartBtn"));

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

	// 왼쪽 아래 2개, 오른쪽 아래 2개
	const SlotInfo slots[] =
	{
		{ WeaponType::Sword,     L"SwordWeapon",     70 },
		{ WeaponType::Lightning, L"LightningWeapon", 190 },
		{ WeaponType::Gas,       L"GasWeapon",       WINDOW_WIDTH - 190 },
		{ WeaponType::Turret,    L"TurretWeapon",    WINDOW_WIDTH - 70 },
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
