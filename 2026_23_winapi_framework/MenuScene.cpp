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

	if (GET_KEYDOWN(Key::F2))
		GET_SINGLE(SceneManager)->LoadScene(L"LRW");

}

void MenuScene::OnRender(HDC hdc)
{


}

#pragma region Init

void MenuScene::InitTechTreBtn()
{
	UIObject* techTreBtn = AddObject<UIObject>(Layer::Default);
	techTreBtn->SetSize({ 350, 350 });
	techTreBtn->SetPos({ WINDOW_CENTER.x - 400, WINDOW_CENTER.y - 100 });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { TechTreeBtn(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"TechTreeBtn");
	btnRender->SetTexture(testBtnTexture);
}

void MenuScene::InitWeaponBtn()
{
	UIObject* weaponBtn = AddObject<UIObject>(Layer::Default);
	weaponBtn->SetSize({ 350, 350 });
	weaponBtn->SetPos({ WINDOW_CENTER.x + 400, WINDOW_CENTER.y - 100 });

	Button* btn = weaponBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { WeaponBtn(); });

	Renderer* btnRender = weaponBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"WeaponBtn");
	btnRender->SetTexture(testBtnTexture);
}

void MenuScene::InitBattleBtn()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::Default);
	startBtn->SetSize({ 300, 150 });
	startBtn->SetPos({ WINDOW_CENTER.x , WINDOW_CENTER.y + 200 });

	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { BattleBtn(); });

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"StartBtn");
	btnRender->SetTexture(testBtnTexture);
}

#pragma endregion


void MenuScene::TechTreeBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"TechTreeScene");
}

void MenuScene::WeaponBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"WeaponTreeScene");
}

void MenuScene::BattleBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
}
