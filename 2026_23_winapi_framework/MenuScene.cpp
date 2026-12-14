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

// 테크트리를 끌어서 볼 수 있는 전체 넓이
const Vector2 TREE_WORLD_SIZE = { 2000, 1500 };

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

	TechTreeDragUpdate();
}

void MenuScene::OnRelease()
{
	m_buttons.clear();
	m_nodes.clear();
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
	m_nodes = NodeInits::InitTechTreeNodes(this);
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

	m_buttons.push_back(startBtn);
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

		m_buttons.push_back(slot);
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

	// 카메라가 보는 화면이 테크트리 넓이 밖으로 나가지 않게 막는다
	Vector2 maxPos = TREE_WORLD_SIZE - Vector2{ WINDOW_WIDTH, WINDOW_HEIGHT };
	cameraPos = Math::BoxClamp(maxPos / 2, maxPos, cameraPos);
}

bool MenuScene::IsMouseOnButton()
{
	Vector2 mouse = Input::GetMousePos();
	for (UIObject* btn : m_buttons)
	{
		if (Math::InBox(btn->GetPos(), btn->GetSize(), mouse))
			return true;
	}

	// 노드는 카메라를 따라 움직이니 카메라 기준 위치로 비교한다
	Vector2 worldMouse = mouse + cameraPos;
	for (TechTreeNode* node : m_nodes)
	{
		if (node->IsActive() && Math::InBox(node->GetPos(), node->GetSize(), worldMouse))
			return true;
	}
	return false;
}

#pragma endregion

void MenuScene::BattleBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
}
