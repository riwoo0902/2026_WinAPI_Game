#include "pch.h"
#include "Window.h"
#include "Resource.h"
#include "Core.h"

Window::Window()
	: m_hInst(nullptr)
	, m_hWnd(nullptr)
{


}

Window::~Window()
{
}

int Window::Run(HINSTANCE hInstance, int nCmdShow)
{
    m_hInst = hInstance;
    MyRegisterClass();
    Create();
    Show(nCmdShow);

    if (!GET_SINGLE(Core)->Init(m_hWnd))
        MessageBox(m_hWnd, L"초기화 실패", L"ERROR",MB_OK);

	return MessageLoop();
}

ATOM Window::MyRegisterClass()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = Window::WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = m_hInst;
    wcex.hIcon = ::LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_MY202623WINAPIFRAMEWORK));
    wcex.hCursor = ::LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = nullptr;
    wcex.lpszClassName = CLASSNAME;
    wcex.hIconSm = ::LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return ::RegisterClassExW(&wcex);
}

void Window::Create()
{
    DWORD style = WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX
        & ~WS_SIZEBOX & ~WS_THICKFRAME;

    RECT windowRt = { 0,0,WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE };

    ::AdjustWindowRect(&windowRt, style, false);

    int winW = windowRt.right - windowRt.left;
    int winH = windowRt.bottom - windowRt.top;
    int posX = (::GetSystemMetrics(SM_CXSCREEN) - winW) / 2;
    int posY = (::GetSystemMetrics(SM_CYSCREEN) - winH) / 2;


    m_hWnd = ::CreateWindowW
    (CLASSNAME, GAME_TITLE, style,
        posX, posY, winW, winH,
        nullptr, nullptr, m_hInst, nullptr);

    //int subPosX = posX - windowRt.left - MAIN_OFFSET;
    //int subPosY = posY - windowRt.top;

    ///*HWND hSubWnd = ::CreateWindowEx(WS_EX_NOACTIVATE, CLASSNAME, L"", WS_POPUP,
    //    subPosX, subPosY, SUB_WIDTH,WINDOW_HEIGHT,m_hWnd,nullptr,m_hInst,nullptr);
    //::ShowWindow(hSubWnd, SW_SHOWMINNOACTIVE);
    //GET_SINGLE(Core)->SetSubHwnd(hSubWnd);*/
}

void Window::Show(int nCmdShow)
{
    ::ShowWindow(m_hWnd, nCmdShow);
}


int Window::MessageLoop()
{
    MSG msg;

    // 기본 메시지 루프입니다:
    while (true)
    {
        if (::PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
        }
        else 
        {
            GET_SINGLE(Core)->GameLoop();
        }
    }

    GET_SINGLE(Core)->CleanUp();

    return (int)msg.wParam;
}

LRESULT CALLBACK Window::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_MOUSEWHEEL: // 기존 프레임 워크는 메시지가 틀렸다
        m_wheelDelta += GET_WHEEL_DELTA_WPARAM(wParam);
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        break;
    default:
        return ::DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}


