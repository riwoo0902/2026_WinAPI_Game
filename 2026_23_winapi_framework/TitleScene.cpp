#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "UIObject.h"



void TitleScene::Init()
{
	InitStartButton();
	m_titleTexture = GET_SINGLE(ResourceManager)->GetTexture(L"GameName");
}

void TitleScene::OnUpdate()
{
	TestUpdate();
}

void TitleScene::OnRender(HDC hdc)
{
	Vector2 textPos = { WINDOW_CENTER.x, WINDOW_CENTER.y - 200};

	Utils::DrawTexture(hdc, m_titleTexture, textPos, {500, 200});
}

void TitleScene::InitStartButton()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetSize({ 200,100 });
	startBtn->SetPos({ WINDOW_CENTER.x, WINDOW_CENTER.y + 200 });

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { GameStart(); });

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
	cout << "Game Start" << '\n';
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}
