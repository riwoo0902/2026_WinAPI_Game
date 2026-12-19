#include "pch.h"
#include "Time.h"
#include "Core.h"

void Time::Init()
{
	::QueryPerformanceCounter(&m_prevCount);
	::QueryPerformanceFrequency(&m_frequency);
}

void Time::Update()
{
	::QueryPerformanceCounter(&m_curCount);
	m_dt = (float)(m_curCount.QuadPart - m_prevCount.QuadPart) 
		/ (float)(m_frequency.QuadPart);

	if (m_dt > m_maxdT)
		m_dt = m_maxdT;

	m_unscaledDT = std::min(m_dt, m_maxdT);

	m_prevCount = m_curCount;

	++m_frameCount;
	m_fpsTimer += m_dt;

	if (m_fpsTimer >= 1.f)
	{
		m_fps = (UINT)(m_frameCount / m_fpsTimer);
		m_frameCount = 0;
		m_fpsTimer -= 1.f;
		UpdateTitle();
	}

	if(m_hitStopRemain > 0.f)
		m_hitStopRemain -= m_unscaledDT;
	m_dt = (m_hitStopRemain > 0.f) ? 0.f : m_unscaledDT * m_scale;
	m_time += m_dt;
}

void Time::UpdateTitle()
{
	// Release build keeps the window title as GAME_TITLE (SlimeSlayer). FPS and DT are shown only in Debug.
#ifdef _DEBUG
	wstring strTitle = std::format(
		L"FPS: {0} DT: {1:.6f} Mouse: {2}, {3}",
		m_fps, m_dt, GET_MOUSEPOS.x, GET_MOUSEPOS.y);
	::SetWindowText(GET_SINGLE(Core)->GetHwnd(),
		strTitle.c_str());
#endif
}
