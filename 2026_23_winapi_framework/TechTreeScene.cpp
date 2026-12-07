#include "pch.h"
#include "TechTreeScene.h"
#include "UIObject.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "SceneManager.h"

void TechTreeScene::Init()
{
	InitBackGround();
	InitExitBtn();
	InitNodes();
	InitGDI();
}

void TechTreeScene::OnUpdate()
{
	TechTreeDragUpdate();
}

void TechTreeScene::OnRender(HDC hdc)
{
	XFORM transform = {};

	transform.eM11 = 1.f;
	transform.eM22 = 1.f;

	transform.eDx = cameraPos.x;
	transform.eDy = cameraPos.y;

	int savedDC = ::SaveDC(hdc);// 현재 DC 상태 저장

	::SetGraphicsMode(hdc, GM_ADVANCED); // Transform에 영향을 받도록 모드 변경(안하면 적용 안됨)
	::SetWorldTransform(hdc, &transform); // 모든 그리기에 XFORM(행렬 연산)을 추가 해서 그려지는 위치나 방향을 변경
	DrawBackground(hdc);
	DrawLinks(hdc);
	DrawNodes(hdc);

	::RestoreDC(hdc, savedDC); // 저장된 DC장태로 변경
}

void TechTreeScene::OnRelease()
{
	::DeleteObject(m_bgBrush);
	::DeleteObject(m_unlockBrush);
	::DeleteObject(m_lockBrush);
	::DeleteObject(m_nodePen);
	::DeleteObject(m_activeLinkPen);
	::DeleteObject(m_lockLinkPen);

	m_bgBrush = m_unlockBrush = m_lockBrush = nullptr;
	m_nodePen = m_activeLinkPen = m_lockLinkPen = nullptr;
}

#pragma region Init

void TechTreeScene::InitBackGround()
{
	Object* backGround = AddObject<Object>(Layer::BackGround);
	backGround->SetPos(WINDOW_CENTER);
	backGround->SetSize({ 100, 100 });

	Renderer* renderer = backGround->AddComponent<Renderer>();
	Texture* backGroundTexture = GET_SINGLE(ResourceManager)
		->GetTexture(L"TechTreeBackGround");
	renderer->SetTexture(backGroundTexture);
}

void TechTreeScene::InitExitBtn()
{
	UIObject* techTreBtn = AddObject<UIObject>(Layer::Default);
	techTreBtn->SetPos({ WINDOW_WIDTH - 75,  75 });
	techTreBtn->SetSize({ 100, 100 });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { TechTreeExit(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"ExitBtn");
	btnRender->SetTexture(testBtnTexture);
}

void TechTreeScene::InitNodes()
{
	float cx = WINDOW_CENTER.x;

	m_nodes = {
		{ { cx,       200 }, L"기본 훈련",   false  },
		{ { cx - 550, 400 }, L"공격력 I",    false  },
		{ { cx,       400 }, L"체력 I",      false  },
		{ { cx + 550, 400 }, L"골드 획득 I", false },
		{ { cx - 700, 600 }, L"공격력 II",   false  },
		{ { cx - 400, 600 }, L"공격 속도",   false },
		{ { cx - 120, 600 }, L"체력 II",     false },
		{ { cx + 120, 600 }, L"방어력",      false },
		{ { cx + 400, 600 }, L"골드 획득 II",false },
		{ { cx + 700, 600 }, L"이자",        false },
		{ { cx - 700, 800 }, L"치명타",      false },
		{ { cx,       800 }, L"보호막",      false },
		{ { cx + 550, 800 }, L"상점 할인",   false },
	};

	m_links = {
		{ 0, 1 }, { 0, 2 }, { 0, 3 },
		{ 1, 4 }, { 1, 5 },
		{ 2, 6 }, { 2, 7 },
		{ 3, 8 }, { 3, 9 },
		{ 4, 10 },
		{ 6, 11 }, { 7, 11 },
		{ 8, 12 }, { 9, 12 },
	};
}

void TechTreeScene::InitGDI()
{
	m_bgBrush     = ::CreateSolidBrush(RGB(30, 34, 45));
	m_unlockBrush = ::CreateSolidBrush(RGB(60, 120, 200));
	m_lockBrush   = ::CreateSolidBrush(RGB(65, 70, 85));

	m_nodePen       = ::CreatePen(PS_SOLID, 3, RGB(220, 225, 235));
	m_activeLinkPen = ::CreatePen(PS_SOLID, 5, RGB(120, 190, 255));
	m_lockLinkPen   = ::CreatePen(PS_SOLID, 3, RGB(100, 105, 120));
}

void TechTreeScene::TechTreeDragUpdate()
{
	if (Input::GetKey(Key::LBUTTON))
	{
		cameraPos += Input::GetMouseDelta() * fDT * DrawSpeed;

		cameraPos = Math::BoxClamp({ 0, 0 }, CameraWorldSize, cameraPos);
	}
}

#pragma endregion

#pragma region Draw

void TechTreeScene::DrawBackground(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, ::GetStockObject(NULL_PEN));
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_bgBrush);

	Utils::DrawRect(hdc, WINDOW_CENTER, { WINDOW_WIDTH + 2, WINDOW_HEIGHT + 2 });

	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);

	Utils::DrawTextBox(hdc, { WINDOW_CENTER.x, 80 }, { 600, 60 },
		L"T E C H   T R E E", RGB(255, 255, 255));
}

void TechTreeScene::DrawLinks(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_lockLinkPen);
	float halfH = m_nodeSize.y / 2;

	for (auto& [from, to] : m_links)
	{
		const TechNodeView& parent = m_nodes[from];
		const TechNodeView& child = m_nodes[to];

		bool active = parent.unlocked && child.unlocked;
		::SelectObject(hdc, active ? m_activeLinkPen : m_lockLinkPen);

		Vector2 start = { parent.pos.x, parent.pos.y + halfH };
		Vector2 end   = { child.pos.x,  child.pos.y - halfH };
		float midY = (start.y + end.y) / 2;

		Utils::DrawLine(hdc, start, { start.x, midY });
		Utils::DrawLine(hdc, { start.x, midY }, { end.x, midY });
		Utils::DrawLine(hdc, { end.x, midY }, end);
	}

	::SelectObject(hdc, oldPen);
}

void TechTreeScene::DrawNodes(HDC hdc)
{
	HPEN oldPen = (HPEN)::SelectObject(hdc, m_nodePen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, m_lockBrush);

	for (auto& node : m_nodes)
	{
		::SelectObject(hdc, node.unlocked ? m_unlockBrush : m_lockBrush);
		Utils::DrawRect(hdc, node.pos, m_nodeSize);

		COLORREF textColor = node.unlocked ? RGB(255, 255, 255) : RGB(150, 155, 170);
		Utils::DrawTextBox(hdc, node.pos, m_nodeSize, node.name, textColor);
	}

	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);
}

void TechTreeScene::TechTreeExit()
{
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}

#pragma endregion
