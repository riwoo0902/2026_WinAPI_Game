#include "pch.h"
#include "WeaponTreeScene.h"
#include "UIObject.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "WeaponManager.h"

void WeaponTreeScene::Init()
{
	InitExitBtn();
	InitWeaponMoveBtns();
	InitWeaponImage();
	InitWeaponSelectBtn();
	InitWeaponTreeOpenBtn();
}

void WeaponTreeScene::OnUpdate()
{
	WeaponImageUpdate();;


}

void WeaponTreeScene::OnRelease()
{
	_weaponTextures.clear();
	weaponImageRender = nullptr;

}

#pragma region Init

void WeaponTreeScene::InitWeaponMoveBtns()
{
#pragma region LeftBtn

	UIObject* leftBtnObject = AddObject<UIObject>(Layer::Default);
	leftBtnObject->SetSize({ 150, 150 });
	leftBtnObject->SetPos(WINDOW_CENTER + Vector2{ -weaponMoveBtnDistance, -100 });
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
	rightBtnObject->SetPos(WINDOW_CENTER + Vector2{ weaponMoveBtnDistance, -100 });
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
	techTreBtn->SetSize({ 100, 100 });
	techTreBtn->SetPos({ WINDOW_WIDTH - 75,  75 });

	Button* btn = techTreBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { WeaponTreeExit_Btn(); });

	Renderer* btnRender = techTreBtn->AddComponent<Renderer>();
	Texture* testBtnTexture = GET_SINGLE(ResourceManager)->GetTexture(L"ExitBtn");
	btnRender->SetTexture(testBtnTexture);
}

void WeaponTreeScene::InitWeaponImage()
{
	Object* weaponImageObject = AddObject<Object>(Layer::Default);

	weaponImageObject->SetSize({ 400, 400 });
	weaponImageObject->SetPos(WINDOW_CENTER + Vector2{ 0, -100 });

	weaponImageRender = weaponImageObject->AddComponent<Renderer>();

	_weaponTextures[WeaponType::Sword] =
		GET_SINGLE(ResourceManager)->GetTexture(L"SwordWeapon");
	_weaponTextures[WeaponType::Lightning] =
		GET_SINGLE(ResourceManager)->GetTexture(L"LightningWeapon");
	_weaponTextures[WeaponType::Gas] =
		GET_SINGLE(ResourceManager)->GetTexture(L"GasWeapon");
	_weaponTextures[WeaponType::Turret] =
		GET_SINGLE(ResourceManager)->GetTexture(L"TurretWeapon");

	weaponImageRender->SetTexture(_weaponTextures[WeaponType::Sword]);
}

void WeaponTreeScene::InitWeaponSelectBtn()
{
	UIObject* WeaponSelectBtnObject = AddObject<UIObject>(Layer::Default);
	WeaponSelectBtnObject->SetSize({ 300, 150 });
	WeaponSelectBtnObject->SetPos(WINDOW_CENTER + Vector2{ -300, 100 });
	Button* WeaponSelectBtn = WeaponSelectBtnObject->AddComponent<Button>();
	WeaponSelectBtn->OnEvent.Subscribe(
		[this](ButtonEvt evt) { SelectWeapon(); });
	Renderer* WeaponSelectRenderer = WeaponSelectBtnObject->AddComponent<Renderer>();
	Texture* WeaponSelectBtnTex = GET_SINGLE(ResourceManager)->GetTexture(L"WeaponSelectBtn");
	WeaponSelectRenderer->SetTexture(WeaponSelectBtnTex);

}

void WeaponTreeScene::InitWeaponTreeOpenBtn()
{

}

#pragma endregion


#pragma region Update

void WeaponTreeScene::WeaponImageUpdate()
{
	weaponImageRender->SetTexture(_weaponTextures[GetCurrentWeapon()]);
}

#pragma endregion

#pragma region Healper

void WeaponTreeScene::MoveWeapon(int dir)
{
	weaponIndex += dir;
	int maxWeaponNumber = (int)WeaponType::Turret;
	while (weaponIndex <= 0)
	{
		weaponIndex += maxWeaponNumber;
	}
	while (weaponIndex > maxWeaponNumber)
	{
		weaponIndex -= maxWeaponNumber;
	}
	cout << weaponIndex << endl;
}

WeaponType WeaponTreeScene::GetCurrentWeapon()
{
	return static_cast<WeaponType>(weaponIndex);
}

void WeaponTreeScene::WeaponTreeExit_Btn()
{
	GET_SINGLE(SceneManager)->LoadScene(L"Menu");
}

void WeaponTreeScene::SelectWeapon()
{
	GET_SINGLE(WeaponManager)->SetWeapon(GetCurrentWeapon());
}


#pragma endregion

