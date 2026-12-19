#include "pch.h"
#include "TreeLine.h"
#include "TechTreeNode.h"

const float LINE_WIDTH = 2.f;                        // 선 굵기 (칸 그림의 1픽셀을 2배로 키운 크기)
const COLORREF BOUGHT_COLOR = RGB(236, 240, 248);    // 양쪽 칸을 모두 샀을 때의 색
const COLORREF NORMAL_COLOR = RGB(104, 112, 150);    // 그 밖의 색

// 선은 꺾이는 점까지 합쳐 점 4개, 토막 3개로 이루어진다
const int POINT_COUNT = 4;
const int SEGMENT_COUNT = 3;

// 다음 칸이 나타날 때 선을 따라 달려가는 에너지 (칸 그림처럼 2배로 키운 크기)
const float ENERGY_TIP_LENGTH = 6.f * 2.f;           // 그려진 선의 끝에서 이만큼은 밝게 덧칠한다
const float ENERGY_HEAD_SIZE = 3.f * 2.f;            // 맨 끝에 그리는 밝은 네모의 크기
// 같은 층 안에서 그리는 순서. 숫자가 작을수록 먼저 그려져서 뒤에 깔린다
// 안 산 선 -> 산 선 -> 칸(0) 순서라서, 겹치는 곳에서는 밝은 선이 위에 오고 칸이 선을 덮는다
const int NORMAL_ZORDER = -2;
const int BOUGHT_ZORDER = -1;

void TreeLine::Update()
{
	// 칸을 사면 선의 색이 바뀌니까, 그리는 순서도 그때그때 다시 맞춘다
	SetZOrder(IsBought() ? BOUGHT_ZORDER : NORMAL_ZORDER);
}

void TreeLine::Render(HDC hdc)
{
	if (m_prev == nullptr || m_next == nullptr)
		return;

	// 선을 얼마나 그릴지 (0 ~ 1). 평소에는 1이고, 다음 칸이 나타나는 중에만 0부터 늘어난다
	float rate = m_next->GetLineRate(m_prev);
	if (rate <= 0.f)
		return;

	Vec2 start = m_prev->GetPos();
	Vec2 end = m_next->GetPos();
	Vec2 half = m_prev->GetSize() / 2.f;   // 칸 한가운데에서 옆면(또는 윗면, 아랫면)까지의 거리

	// 선이 지나가는 점 4개를 출발점부터 차례로 담는다
	Vec2 points[POINT_COUNT];

	float dx = end.x - start.x;
	float dy = end.y - start.y;

	if (std::abs(dx) < m_prev->GetSize().x)
	{
		// 두 칸이 위아래로 놓인 경우 (가로 거리가 칸 너비보다 짧아서 옆면끼리는 이을 수 없다)
		// 아랫면(또는 윗면) 가운데에서 나가서 세로 -> 가로 -> 세로로 잇는다
		float dir = dy > 0.f ? 1.f : -1.f;   // 상대 칸이 아래에 있으면 1, 위에 있으면 -1
		Vec2 from = { start.x, start.y + half.y * dir };
		Vec2 to = { end.x, end.y - half.y * dir };
		float midY = (from.y + to.y) / 2.f;   // 두 면 사이의 세로 한가운데

		points[0] = from;
		points[1] = { from.x, midY };
		points[2] = { to.x, midY };
		points[3] = to;
	}
	else
	{
		// 두 칸이 좌우로 놓인 경우
		// 옆면 가운데에서 나가서 가로 -> 세로 -> 가로로 잇는다
		// 두 칸의 높이가 같으면 가운데 세로 토막의 길이가 0이라서 가로선 하나로 보인다
		float dir = dx > 0.f ? 1.f : -1.f;   // 상대 칸이 오른쪽에 있으면 1, 왼쪽에 있으면 -1
		Vec2 from = { start.x + half.x * dir, start.y };
		Vec2 to = { end.x - half.x * dir, end.y };
		float midX = (from.x + to.x) / 2.f;   // 두 옆면 사이의 가로 한가운데

		points[0] = from;
		points[1] = { midX, from.y };
		points[2] = { midX, to.y };
		points[3] = to;
	}

	// 선 전체의 길이 = 토막 3개의 길이를 더한 값
	float totalLength = 0.f;
	for (int i = 0; i < SEGMENT_COUNT; ++i)
		totalLength += (points[i + 1] - points[i]).Length();

	// 출발점부터 진행률만큼만 그린다
	float drawLength = totalLength * rate;

	HBRUSH brush = ::CreateSolidBrush(IsBought() ? BOUGHT_COLOR : NORMAL_COLOR);
	DrawPath(hdc, brush, points, 0.f, drawLength);
	// 만든 브러시는 다 쓰고 나서 지워 준다
	::DeleteObject(brush);

	// 아직 다 뻗지 않았으면 에너지가 달려가는 중이다. 끝부분을 밝게 덧칠하고 맨 끝에 네모를 그린다
	if (rate < 1.f)
	{
		HBRUSH energyBrush = ::CreateSolidBrush(BOUGHT_COLOR);

		float tipStart = std::max(drawLength - ENERGY_TIP_LENGTH, 0.f);
		DrawPath(hdc, energyBrush, points, tipStart, drawLength);

		Vec2 headPos = GetPathPoint(points, drawLength);
		RECT head = Utils::MakeRect(headPos, { ENERGY_HEAD_SIZE, ENERGY_HEAD_SIZE });
		::FillRect(hdc, &head, energyBrush);

		::DeleteObject(energyBrush);
	}
}

void TreeLine::DrawPath(HDC hdc, HBRUSH brush, Vec2 points[], float startLen, float endLen)
{
	// 출발점에서 잰 거리로 startLen부터 endLen까지의 부분만 그린다
	float passed = 0.f;   // 지금 보는 토막이 시작되기 전까지 지나온 길이

	for (int i = 0; i < SEGMENT_COUNT; ++i)
	{
		Vec2 a = points[i];
		Vec2 b = points[i + 1];
		float length = (b - a).Length();

		// 그릴 부분이 이 토막 안에서는 어디부터 어디까지인지 (토막의 시작점에서 잰 거리)
		float from = std::max(startLen - passed, 0.f);
		float to = std::min(endLen - passed, length);

		// 길이가 0인 토막이거나 그릴 부분이 이 토막에 걸치지 않으면 넘어간다
		if (length > 0.f && from < to)
		{
			Vec2 dir = (b - a) / length;   // 토막이 뻗는 방향 (길이 1)
			DrawSegment(hdc, brush, a + dir * from, a + dir * to);
		}

		passed += length;
	}
}

Vec2 TreeLine::GetPathPoint(Vec2 points[], float len)
{
	// 출발점에서 선을 따라 len만큼 간 곳의 위치를 구한다
	float passed = 0.f;

	for (int i = 0; i < SEGMENT_COUNT; ++i)
	{
		Vec2 a = points[i];
		Vec2 b = points[i + 1];
		float length = (b - a).Length();

		// 찾는 곳이 이 토막 안에 있으면, 토막의 시작점에서 남은 거리만큼 간 곳이다
		if (length > 0.f && len <= passed + length)
		{
			Vec2 dir = (b - a) / length;
			return a + dir * (len - passed);
		}

		passed += length;
	}

	// 끝까지 갔으면 도착점
	return points[POINT_COUNT - 1];
}

void TreeLine::SetNodes(TechTreeNode* prev, TechTreeNode* next)
{
	m_prev = prev;
	m_next = next;
}

bool TreeLine::IsBought()
{
	if (m_prev == nullptr || m_next == nullptr)
		return false;

	// 뒤 칸은 산 모습으로 바뀐 순간(눌린 연출이 끝난 뒤)부터 밝게 그린다
	return m_prev->IsUpgrade() && m_next->IsBuyShown();
}

void TreeLine::DrawSegment(HDC hdc, HBRUSH brush, Vec2 from, Vec2 to)
{
	// 선 한 토막을 사각형으로 칠한다
	// 두 끝점을 감싸는 네모를 굵기의 절반만큼 사방으로 넓히면, 굵기가 정확하고 꺾이는 모서리도 빈틈없이 채워진다
	float halfWidth = LINE_WIDTH / 2.f;

	RECT rt;
	rt.left = (LONG)(std::min(from.x, to.x) - halfWidth);
	rt.top = (LONG)(std::min(from.y, to.y) - halfWidth);
	rt.right = (LONG)(std::max(from.x, to.x) + halfWidth);
	rt.bottom = (LONG)(std::max(from.y, to.y) + halfWidth);

	::FillRect(hdc, &rt, brush);
}
