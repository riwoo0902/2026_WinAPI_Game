#include "pch.h"
#include "MenuScene.h"
#include "Button.h"
#include "Animator.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "UIObject.h"
#include "SceneManager.h"


void MenuScene::Init()
{
	InitTechTreBtn();
	InitWeaponBtn();
	InitBattleBtn();
}

void MenuScene::OnUpdate()
{



}

void MenuScene::OnRender(HDC hdc)
{


}

#pragma region Init

void MenuScene::InitTechTreBtn()
{
	UIObject* techTreBtn = AddObject<UIObject>(Layer::Default);
	techTreBtn->SetSize({ 400, 400 });
	techTreBtn->SetPos({ WINDOW_CENTER.x - 500, WINDOW_CENTER.y });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { TechTreeBtn(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"TechTreeBtn");
	btnRender->SetTexture(testBtnTexture);
}

void MenuScene::InitWeaponBtn()
{
	UIObject* weaponBtn = AddObject<UIObject>(Layer::Default);
	weaponBtn->SetSize({ 400, 400 });
	weaponBtn->SetPos({ WINDOW_CENTER.x + 500, WINDOW_CENTER.y });

	Button* btn = weaponBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { WeaponBtn(); });

	Renderer* btnRender = weaponBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"WeaponBtn");
	btnRender->SetTexture(testBtnTexture);
}

void MenuScene::InitBattleBtn()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetSize({ 300, 150 });
	startBtn->SetPos({ WINDOW_CENTER.x , WINDOW_CENTER.y + 400 });

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this]() { BattleBtn(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"StartBtn");
	btnRender->SetTexture(testBtnTexture);
}

#pragma endregion


void MenuScene::TechTreeBtn()
{
	cout << "테크 트리" << '\n';
	GET_SINGLE(SceneManager)->LoadScene(L"TechTreeScene");
}

void MenuScene::WeaponBtn()
{
	cout << "무기" << '\n';
}

void MenuScene::BattleBtn()
{
	cout << "전투 시작" << '\n';
}
