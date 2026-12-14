#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "UIObject.h"



void TitleScene::Init()
{
	InitGameTitleImage();
	InitStartButton();
}

void TitleScene::OnUpdate()
{
	TestUpdate();
}

void TitleScene::OnRender(HDC hdc)
{
	
}

void TitleScene::InitGameTitleImage()
{
	UIObject* gameTitle = AddObject<UIObject>(Layer::Default);
	gameTitle->SetSize({ 500, 200 });
	gameTitle->SetPos({ WINDOW_CENTER.x, WINDOW_CENTER.y - 200 });

	Renderer* titleRender = gameTitle->AddComponent<Renderer>();
	Texture* m_titleTexture = GET_SINGLE(ResourceManager)->GetTexture(L"GameName");
	titleRender->SetTexture(m_titleTexture);
}

void TitleScene::InitStartButton()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetSize({ 200,100 });
	startBtn->SetPos({ WINDOW_CENTER.x, WINDOW_CENTER.y + 200 });

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { GameStart(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"StartBtn");
	btnRender->SetTexture(testBtnTexture);
}

void TitleScene::TestUpdate()
{
	if (GET_KEYDOWN(Key::F1))
		GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
	if (GET_KEYDOWN(Key::F2))
		GET_SINGLE(SceneManager)->LoadScene(L"LRW");
}

void TitleScene::GameStart()
{
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}
