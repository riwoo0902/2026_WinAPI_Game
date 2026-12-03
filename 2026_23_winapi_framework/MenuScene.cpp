#include "pch.h"
#include "MenuScene.h"
#include "Button.h"
#include "Animator.h"

void MenuScene::Init()
{
	 Button* startButton = AddObject<Button>(Layer::Default);
	 Animator* animator = startButton->AddComponent<Animator>();



}

void MenuScene::OnUpdate()
{

}

void MenuScene::OnRender(HDC hdc)
{

}
