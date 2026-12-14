#pragma once

// 슬라임이 다닐 수 있는 땅인지 알려준다
namespace BattleArea
{
	// 슬라임이 다닐 수 있는 바깥 테두리를 정한다 (타이틀처럼 화면 일부만 쓸 때)
	void SetBounds(RECT bounds);
	// 테두리를 전투 씬 기본값(화면 전체에서 가장자리를 뺀 곳)으로 되돌린다
	void ResetBounds();
	bool IsBlocked(Vec2 pos);
	Vec2 GetRandomPos();
}
