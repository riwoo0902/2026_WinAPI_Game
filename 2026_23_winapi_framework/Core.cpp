#include "pch.h"
#include "Core.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "CollisionManager.h"

void Core::GameLoop()
{
	MainUpdate();
	MainRender();
}

void Core::CleanUp()
{
	GET_SINGLE(SceneManager)->Release();
	GET_SINGLE(ResourceManager)->Release();
	ReleaseBackBuffer();
	//::ReleaseDC(m_hSubWnd, m_hSubDC);
	::ReleaseDC(m_hWnd, m_hDC);
}

bool Core::Init(HWND hWnd)
{
	Time::Init();
	m_hWnd = hWnd;
	m_hDC = ::GetDC(m_hWnd);
	::SetStretchBltMode(m_hDC, COLORONCOLOR);

	if (!GET_SINGLE(ResourceManager)->Init())
		return false;
	GET_SINGLE(SceneManager)->Init();
	//obj.SetPos({ WINDOW_WIDTH / 2,WINDOW_HEIGHT / 2 });
	//obj.SetSize({ 100,100 });

	CreateBackBuffer();

	return true;
}

void Core::MainUpdate()
{
	Time::Update();
	Input::Update();
	GET_SINGLE(SceneManager)->Update();
	GET_SINGLE(CollisionManager)->Update();
	GET_SINGLE(SceneManager)->Flush();
	/*Vector2 pos = obj.GetPos();

	if (GET_KEY(Key::LEFT))
		pos.x -= 100 * fDT;
	if (GET_KEY(Key::RIGHT))
		pos.x += 100 * fDT;

	pos.y += GET_WHEEL;

	obj.SetPos(pos);*/

}

void Core::CreateBackBuffer()
{
	m_hAlphaBit = ::CreateCompatibleBitmap(m_hDC, 1, 1);
	m_hAlphaDC = ::CreateCompatibleDC(m_hDC);
	m_hOldAlphaBit = (HBITMAP)::SelectObject(m_hAlphaDC, m_hAlphaBit);

	m_hTempBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hTempDC = ::CreateCompatibleDC(m_hDC);
	m_hOldTempBit = (HBITMAP)::SelectObject(m_hTempDC, m_hTempBit);

	m_hBackBit = ::CreateCompatibleBitmap(
		m_hDC, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT);

	m_hBackDC = ::CreateCompatibleDC(m_hDC);

	::SelectObject(m_hBackDC, m_hBackBit);
}

void Core::MainRender()
{
	::PatBlt(m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITENESS);
	GET_SINGLE(SceneManager)->Render(m_hBackDC);

	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,
	//	m_hBackDC, 0, 0, SRCCOPY); // 고속 복사

	::StretchBlt(m_hDC, 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE,
		m_hBackDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, SRCCOPY);

	//::PatBlt(m_hBackDC, -MAIN_OFFSET, 0, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT, WHITENESS);;
	//
	//GET_SINGLE(SceneManager)->Render(m_hBackDC);

	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,
	//	m_hBackDC, 0, 0, SRCCOPY); // 고속 복사

	//::BitBlt(m_hSubDC, 0, 0, SUB_WIDTH, WINDOW_HEIGHT,
	//	m_hBackDC, -MAIN_OFFSET, 0, SRCCOPY); // 고속 복사
	


	//::BitBlt(); // 그냥 옴기기
	//::TransparentBlt(); // 색깔 제거
	//::StretchBlt(); // 확대 축소
	//::PatBlt(); // 색을 채울때
	//::PlgBlt(); // 회전
	//::AlphaBlend(); // 알파값

	////::MaskBlt();

}

void Core::ReleaseBackBuffer()
{
	::DeleteDC(m_hAlphaDC);
	::DeleteObject(m_hAlphaBit);

	::DeleteDC(m_hTempDC);
	::DeleteObject(m_hTempBit);

	::DeleteDC(m_hBackDC);
	::DeleteObject(m_hBackBit);
}
