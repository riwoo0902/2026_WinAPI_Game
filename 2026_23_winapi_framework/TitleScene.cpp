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
}

void TitleScene::OnUpdate()
{
	TestUpdate();
}

void TitleScene::OnRender(HDC hdc)
{
	Vector2 textPos = ;

	Utils::DrawTexture(hdc, m_titleTexture, textPos, );
}

void TitleScene::InitGameTitleImage()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetPos({ WINDOW_CENTER.x, WINDOW_CENTER.y - 200 });
	startBtn->SetSize({ 500, 200 });

	Renderer* render = startBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"GameName");
	render->SetTexture(testBtnTexture);
}

void TitleScene::InitStartButton()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetPos({ WINDOW_CENTER.x, WINDOW_CENTER.y + 200 });
	startBtn->SetSize({ 200,100 });

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { GameStart(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	Texture* m_titleTexture = GET_SINGLE(ResourceManager)->GetTexture(L"StartBtn");
	btnRender->SetTexture(m_titleTexture);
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
