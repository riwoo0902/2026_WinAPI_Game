#include "pch.h"
#include "LightningBolt.h"

// 선의 모습이 바뀌는 단계 하나의 길이 (낙뢰 ThunderStrike의 한 단계와 같다)
const float STAGE_TIME = 0.065f;
const int STAGE_COUNT = 3;
// 단계마다의 선 굵기와 색 : 굵은 흰색 → 조금 가는 하늘색 → 가는 파란색
const int BOLT_WIDTH[STAGE_COUNT] = { 6, 4, 2 };
const COLORREF BOLT_COLOR[STAGE_COUNT] = { RGB(240, 252, 255), RGB(140, 220, 255), RGB(60, 110, 230) };
// 꺾이는 점이 곧은 선에서 옆으로 벗어나는 최대 거리
const float SHAKE_SIZE = 7.f;

void LightningBolt::Update()
{
	m_timer += fDT;

	// 세 단계를 다 보여 줬으면 사라진다
	if (m_timer >= STAGE_TIME * STAGE_COUNT)
		Destroy();
}

void LightningBolt::Render(HDC hdc)
{
	int stage = (int)(m_timer / STAGE_TIME);
	if (stage >= STAGE_COUNT)
		return;

	// 지금 단계의 굵기와 색으로 펜을 만들어서, 점과 점 사이를 차례로 잇는다
	HPEN pen = ::CreatePen(PS_SOLID, BOLT_WIDTH[stage], BOLT_COLOR[stage]);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);

	for (int i = 0; i < BOLT_POINT_COUNT - 1; ++i)
		Utils::DrawLine(hdc, m_points[i], m_points[i + 1]);

	// 원래 펜으로 되돌리고, 만든 펜은 지워 준다
	::SelectObject(hdc, oldPen);
	::DeleteObject(pen);
}

void LightningBolt::SetLine(Vec2 start, Vec2 end)
{
	// 시작과 끝을 잇는 곧은 선을 같은 간격으로 나누고,
	// 중간 점들만 옆으로 조금씩 밀어서 꺾인 선을 만든다
	Vec2 line = end - start;
	Vec2 dir = line.Normalized();
	Vec2 side = { -dir.y, dir.x };   // 선과 직각인 방향 (옆 방향)

	for (int i = 0; i < BOLT_POINT_COUNT; ++i)
	{
		// 이 점이 시작(0)과 끝(1) 사이의 어디쯤인지
		float rate = (float)i / (BOLT_POINT_COUNT - 1);
		m_points[i] = start + line * rate;

		// 양 끝 점은 정확한 자리에 있어야 하니까 밀지 않는다
		if (i == 0 || i == BOLT_POINT_COUNT - 1)
			continue;

		// -1 ~ 1 사이의 무작위 값만큼 옆으로 민다
		float random = (rand() % 201 - 100) / 100.f;
		m_points[i] += side * (random * SHAKE_SIZE);
	}
}
