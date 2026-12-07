#pragma once
#include "Object.h"

class LineObject : public Object
{
public:
	LineObject();
public:
	void Render(HDC hdc) override;
public:
	void SetLine(Vector2 start, Vector2 end);
	void SetPen(HPEN pen);
private:
	Vector2 m_start;
	Vector2 m_end;
	HPEN m_pen;
	bool m_usePen;
};

