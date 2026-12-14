#include "pch.h"
#include "LineObject.h"

LineObject::LineObject()
	: m_start({ 0, 0 })
	, m_end({ 0, 0 })
	, m_usePen(false)
{

}

void LineObject::Render(HDC hdc)
{
	HPEN oldPen = nullptr;
	if (m_usePen)
		oldPen = (HPEN)SelectObject(hdc, m_pen);
	Utils::DrawLine(hdc, m_start, m_end);
	if (oldPen != nullptr)
		SelectObject(hdc, oldPen);
}

void LineObject::SetLine(Vector2 start, Vector2 end)
{
	m_start = start;
	m_end = end;
}

void LineObject::SetPen(HPEN pen)
{
	m_usePen = true;
	m_pen = pen;
}
