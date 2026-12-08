#include "pch.h"
#include "TechTreeScene.h"
#include "UIObject.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Background.h"
#include "NodeInits.h"

void TechTreeScene::Init()
{
	InitBackGround();
	InitExitBtn();
	InitNodes();
}

void TechTreeScene::OnUpdate()
{
	TechTreeDragUpdate();
	CameraZoomUpdate();
}

void TechTreeScene::OnRender(HDC hdc)
{ 
	
}

void TechTreeScene::OnRelease()
{
	

}

#pragma region Init

void TechTreeScene::InitBackGround()
{
	Background* backGround = AddObject<Background>(Layer::BackGround);
	backGround->SetPos(WINDOW_CENTER);
	backGround->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });

	Renderer* renderer = backGround->AddComponent<Renderer>();
	Texture* backGroundTexture = GET_SINGLE(ResourceManager)
		->GetTexture(L"TechTreeBackGround");
	renderer->SetTexture(backGroundTexture);
}

void TechTreeScene::InitExitBtn()
{
	UIObject* techTreBtn = AddObject<UIObject>(Layer::UI);
	//techTreBtn->isUIObject = true;
	techTreBtn->SetPos({ WINDOW_WIDTH - 75,  75 });
	techTreBtn->SetSize({ 100, 100 });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { TechTreeExitBtn(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"ExitBtn");
	btnRender->SetTexture(testBtnTexture);
}

void TechTreeScene::InitNodes()
{
	NodeInits::InitTechTreeNodes(this);
}

#pragma endregion

#pragma region Update

void TechTreeScene::TechTreeDragUpdate()
{
	if (Input::GetKey(Key::LBUTTON))
	{
		cameraPos -= Input::GetMouseDelta() * fDT * DrawSpeed;

		cameraPos = Math::BoxClamp({ 0, 0 }, CameraWorldSize, cameraPos);
	}
}

void TechTreeScene::CameraZoomUpdate()
{
	if (Input::GetWheel() == 0) return;

	cameraZoom *= std::pow(2.f, fDT * Input::GetWheel());
}

#pragma endregion

void TechTreeScene::TechTreeExitBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}