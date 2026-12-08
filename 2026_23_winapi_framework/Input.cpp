#include "pch.h"
#include "Input.h"
#include "Core.h"
#include "Window.h"

void Input::Update()
{
	HWND hwnd = GET_SINGLE(Core)->GetHwnd();
	bool focused = (hwnd == ::GetFocus());

	for (int vk = 1;vk < KEY_COUNT; ++vk)
	{
		bool pressNow = focused && (::GetAsyncKeyState(vk) & 0x8000) != 0;
		KeyState& state = m_keys[vk];
		bool pressPrev = (state == KeyState::DOWN ||
			state == KeyState::PRESS);

		if (pressNow)
			state = pressPrev ? KeyState::PRESS : KeyState::DOWN;
		else
			state = pressPrev ? KeyState::UP : KeyState::NONE;
	}

	POINT pt = {};
	::GetCursorPos(&pt);
	::ScreenToClient(hwnd, &pt);

	m_preMousePos = m_mousePos;
	m_mousePos = Vector2(pt.x, pt.y);

	m_wheel = Window::ConsumeWheel();// / WHEEL_DELTA;
}
