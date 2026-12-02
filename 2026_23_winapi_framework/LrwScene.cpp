#include "pch.h"
#include "LrwScene.h"
#include "Button.h"


void LrwScene::Init()
{
	Button* button = AddObject<Button>(Layer::Default);

	button->SetSize({ 500,500 });
	button->SetPos({ 500,500 });

	button->OnEvent.Subscribe([](){ Test::Print("1234"); });
}

void LrwScene::OnUpdate()
{

}

void LrwScene::OnRender(HDC hdc)
{

}

void LrwScene::OnRelease()
{

}
