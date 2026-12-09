#include "pch.h"
#include "WeaponTreeScene.h"
#include "UIObject.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "SceneManager.h"

void WeaponTreeScene::Init()
{
	InitExitBtn();
	InitWeaponMoveBtns();
	InitWeaponImage();
}

void WeaponTreeScene::OnUpdate()
{



}

void WeaponTreeScene::OnRelease()
{



}

void WeaponTreeScene::InitWeaponMoveBtns()
{
#pragma region LeftBtn

	UIObject* leftBtnObject = AddObject<UIObject>(Layer::Default);
	leftBtnObject->SetSize({ 150, 150 });
	leftBtnObject->SetPos(WINDOW_CENTER + Vector2{ -weaponMoveBtnDistance, 0 });
	Button* leftBtn = leftBtnObject->AddComponent<Button>();
	leftBtn->OnEvent.Subscribe(
		[this](ButtonEvt evt) { MoveWeapon(-1); });
	Renderer* leftRender = leftBtnObject->AddComponent<Renderer>();
	Texture* leftTex = GET_SINGLE(ResourceManager)->GetTexture(L"LeftBtn");
	leftRender->SetTexture(leftTex);

#pragma endregion

#pragma region Right Btn

	UIObject* rightBtnObject = AddObject<UIObject>(Layer::Default);
	rightBtnObject->SetSize({ 150, 150 });
	rightBtnObject->SetPos(WINDOW_CENTER + Vector2{ weaponMoveBtnDistance, 0 });
	Button* rightBtn = rightBtnObject->AddComponent<Button>();
	rightBtn->OnEvent.Subscribe(
		[this](ButtonEvt evt) { MoveWeapon(1); });
	Renderer* rightRender = rightBtnObject->AddComponent<Renderer>();
	Texture* rightTex = GET_SINGLE(ResourceManager)->GetTexture(L"RightBtn");
	rightRender->SetTexture(rightTex);

#pragma endregion

}

void WeaponTreeScene::InitExitBtn()
{
	UIObject* techTreBtn = AddObject<UIObject>(Layer::Default);
	//techTreBtn->isUIObject = true;
	techTreBtn->SetPos({ WINDOW_WIDTH - 75,  75 });
	techTreBtn->SetSize({ 100, 100 });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { WeaponTreeExitBtn(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"ExitBtn");
	btnRender->SetTexture(testBtnTexture);
}

void WeaponTreeScene::InitWeaponImage()
{





}


void WeaponTreeScene::MoveWeapon(int dir)
{
	weaponNumber += dir;
	int maxWeaponindex = (int)WeaponType::Turret;
	while (weaponNumber < 0)
	{
		weaponNumber += (int);
	}
	while (weaponNumber > 0)
	{
		weaponNumber += (int)WeaponType::Turret;
	}
	//cout << (int)GetCurrentWeapon(weaponNumber);
}

WeaponType WeaponTreeScene::GetCurrentWeapon()
{
	
	return WeaponType::Default;
}

void WeaponTreeScene::WeaponTreeExitBtn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}

