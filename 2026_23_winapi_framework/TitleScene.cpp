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
	if (GET_KEYDOWN(Key::F1))
		GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
	if (GET_KEYDOWN(Key::F2))
		GET_SINGLE(SceneManager)->LoadScene(L"LRW");
}

void TitleScene::OnRender(HDC hdc)
{
	Utils::DrawTextColor(hdc, 
		{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
		L"TITLE: Press Enter");


}
