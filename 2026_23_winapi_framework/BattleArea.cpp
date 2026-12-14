#include "pch.h"
#include "BattleArea.h"

namespace BattleArea
{
	// 화면 가장자리 (아래쪽은 나무가 줄지어 있어서 더 넓게)
	const int SIDE_MARGIN = 40;
	const int BOTTOM_MARGIN = 75;

	// 슬라임이 다닐 수 있는 바깥 테두리 (left, top, right, bottom)
	// static을 붙여서 이 파일 안에서만 보이게 한다
	static RECT s_bounds = { SIDE_MARGIN, SIDE_MARGIN, WINDOW_WIDTH - SIDE_MARGIN, WINDOW_HEIGHT - BOTTOM_MARGIN };

	void SetBounds(RECT bounds)
	{
		s_bounds = bounds;
	}

	void ResetBounds()
	{
		s_bounds = { SIDE_MARGIN, SIDE_MARGIN, WINDOW_WIDTH - SIDE_MARGIN, WINDOW_HEIGHT - BOTTOM_MARGIN };
	}

	bool IsBlocked(Vec2 pos)
	{
		// 배경 그림에서 나무, 연못이 있는 자리 (left, top, right, bottom)
		static const RECT BLOCKS[] =
		{
			{ 0, 0, 205, 100 },
			{ 465, 0, 550, 65 },
			{ 800, 25, 1075, 225 },
			{ 1105, 0, 1265, 110 },
			{ 1105, 205, 1280, 365 },
			{ 25, 300, 105, 395 },
			{ 5, 555, 85, 650 },
			{ 105, 510, 245, 650 },
			{ 520, 560, 660, 650 },
			{ 1225, 385, 1280, 470 }
		};

		if (pos.x < s_bounds.left || pos.x > s_bounds.right)
			return true;
		if (pos.y < s_bounds.top || pos.y > s_bounds.bottom)
			return true;

		POINT pt = { (LONG)pos.x, (LONG)pos.y };
		for (const RECT& block : BLOCKS)
		{
			if (::PtInRect(&block, pt))
				return true;
		}
		return false;
	}

	Vec2 GetRandomPos()
	{
		int width = s_bounds.right - s_bounds.left;
		int height = s_bounds.bottom - s_bounds.top;

		Vec2 pos = Vec2(s_bounds.left + rand() % width, s_bounds.top + rand() % height);
		while (IsBlocked(pos))
			pos = Vec2(s_bounds.left + rand() % width, s_bounds.top + rand() % height);
		return pos;
	}
}
