#pragma once
#include <fstream>
#include <filesystem>
#include "Core.h"

// 임시 성능 측정용. 원인 찾으면 지울 것
struct PerfProbe
{
    enum { PUMP, UPDATE, PHYSICS, BACKGROUND, OBJECTS, SCENE_UI, STRETCH_TEST, BITBLT_TEST, INPUT_TEST, END };

    inline static double sum[END] = {};
    inline static LARGE_INTEGER last = {};
    inline static int frames = 0;
    inline static bool first = true;

    // 직전 Mark부터 지금까지 걸린 시간을 section에 더한다
    static void Mark(int section)
    {
        LARGE_INTEGER now, freq;
        ::QueryPerformanceCounter(&now);
        ::QueryPerformanceFrequency(&freq);
        if (last.QuadPart != 0)
            sum[section] += (double)(now.QuadPart - last.QuadPart) * 1000.0 / (double)freq.QuadPart;
        last = now;
    }

    // 엔진이 하는 일을 똑같이 한 번 더 해서 각각 얼마나 걸리는지 잰다
    static void TestPump(HDC backDC)
    {
        HDC mainDC = GET_SINGLE(Core)->GetMainDC();

        ::StretchBlt(mainDC, 0, 0, WINDOW_WIDTH * SCALE, WINDOW_HEIGHT * SCALE,
            backDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, SRCCOPY);
        ::GdiFlush();
        Mark(STRETCH_TEST);

        ::BitBlt(mainDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, backDC, 0, 0, SRCCOPY);
        ::GdiFlush();
        Mark(BITBLT_TEST);

        for (int vk = 1; vk < 256; ++vk)
            ::GetAsyncKeyState(vk);
        Mark(INPUT_TEST);
    }

    // 1초치가 쌓이면 파일에 한 줄 쓴다
    static void EndFrame(int enemies, bool gameEnd)
    {
        ++frames;
        double total = 0.0;
        for (double s : sum)
            total += s;
        if (total < 1000.0)
            return;

        wchar_t buf[MAX_PATH] = {};
        ::GetModuleFileNameW(nullptr, buf, MAX_PATH);
        std::filesystem::path path = std::filesystem::path(buf).parent_path() / L"perf_log.txt";
        std::ofstream file(path, first ? std::ios::trunc : std::ios::app);
        if (first)
        {
#ifdef _DEBUG
            file << "build=Debug\n";
#else
            file << "build=Release\n";
#endif
            HWND hWnd = GET_SINGLE(Core)->GetHwnd();
            RECT rc = {};
            ::GetClientRect(hWnd, &rc);
            DEVMODE dm = {};
            dm.dmSize = sizeof(dm);
            ::EnumDisplaySettings(nullptr, ENUM_CURRENT_SETTINGS, &dm);
            file << "client=" << rc.right << "x" << rc.bottom
                << " dpi=" << ::GetDpiForWindow(hWnd)
                << " logpixels=" << ::GetDeviceCaps(GET_SINGLE(Core)->GetMainDC(), LOGPIXELSX)
                << " screen=" << ::GetSystemMetrics(SM_CXSCREEN) << "x" << ::GetSystemMetrics(SM_CYSCREEN)
                << " display=" << dm.dmPelsWidth << "x" << dm.dmPelsHeight << "@" << dm.dmDisplayFrequency << "hz"
                << " bpp=" << dm.dmBitsPerPel << "\n";
            file << "fps enemies end | pump update physics background objects sceneUI | stretchTest bitbltTest inputTest (ms per frame)\n";
            first = false;
        }
        file << (int)(frames * 1000.0 / total) << " " << enemies << " " << gameEnd << " |";
        for (int i = 0; i < END; ++i)
        {
            if (i == STRETCH_TEST)
                file << " |";
            file << " " << sum[i] / frames;
        }
        file << "\n";

        for (double& s : sum)
            s = 0.0;
        frames = 0;
    }
};
