#pragma once


class Window
{
public:
	Window();
	~Window();
public:
	int Run(HINSTANCE hInstance, int nCmdShow);
private:
	ATOM MyRegisterClass();
	void Create();
	void Show(int nCmdShow);
	int MessageLoop();
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
public:
	inline HWND GetHWND()
	{
		return m_hWnd;
	}
	static int ConsumeWheel()
	{
		int delta = m_wheelDelta;
		m_wheelDelta = 0;
		return delta;
	}
private:
	HINSTANCE m_hInst;
	HWND      m_hWnd;
	inline static const wchar_t* CLASSNAME = L"FRAMEWORK";
	inline static int m_wheelDelta = 0;

};

