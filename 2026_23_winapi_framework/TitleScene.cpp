#include "pch.h"
#include "TitleScene.h"
#include "SceneManager.h"

void TitleScene::Init()
{

}

void TitleScene::OnUpdate()
{
	if (GET_KEYDOWN(Key::ENTER))
		GET_SINGLE(SceneManager)->LoadScene(L"Game");

}

void TitleScene::OnRender(HDC hdc)
{
	Utils::DrawTextColor(hdc, 
		{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
		L"TITLE: Press Enter");


}
