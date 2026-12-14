#include "pch.h"
#include "IrisEffect.h"

// 닫히는 순서: 작은 원이 될 때까지 줄어든다 → 살짝 부푼다 → 한 번에 닫힌다 → 까만 화면으로 잠깐 있는다
// 단계가 바뀌는 순간마다 속도가 0이 되게 해서, 움직임이 뚝 끊기지 않고 이어진다
// 열릴 때는 이 순서를 그대로 거꾸로 돌린다
const float SHRINK_TIME = 0.7f;   // 작은 원이 될 때까지 줄어드는 시간
const float SWELL_TIME = 0.3f;    // 작은 원이 살짝 부푸는 시간
const float SNAP_TIME = 0.2f;     // 부푼 원이 닫히는 시간
const float BLACK_TIME = 0.2f;    // 다 닫힌 뒤 까만 화면으로 있는 시간
// 원이 움직이는 전체 시간
const float PLAY_TIME = SHRINK_TIME + SWELL_TIME + SNAP_TIME;
// 작은 원의 반지름과, 거기서 부풀어 커지는 크기
const float HOLD_RADIUS = 94.f;
const float SWELL_SIZE = 30.f;
// 화면을 덮는 막의 색
const COLORREF IRIS_COLOR = RGB(16, 14, 28);
// 원 테두리의 계단 한 칸 크기 (작을수록 원이 줄어들 때 테두리가 덜 덜컥거린다)
const int PIXEL_SIZE = 2;

void IrisEffect::Update()
{
	if (m_state == State::None)
		return;

	m_timer += fDT;

	if (m_state == State::Close)
	{
		// 닫을 때는 시간이 흐르는 대로 반지름을 구한다. 다 닫힌 뒤에는 0인 채로 둔다
		m_radius = GetRadius(std::min(m_timer, PLAY_TIME));
		return;
	}

	// 열 때는 닫힐 때의 움직임을 끝에서부터 거꾸로 읽는다
	if (m_timer >= PLAY_TIME)
	{
		m_state = State::None;   // 다 열렸으면 더 그리지 않는다
		return;
	}
	m_radius = GetRadius(PLAY_TIME - m_timer);
}

float IrisEffect::GetRadius(float time) const
{
	// 닫히기 시작한 지 time초가 지났을 때의 반지름
	if (time < SHRINK_TIME)
	{
		// 1단계: 처음 크기에서 작은 원까지 줄어든다
		// remain은 남은 정도 (1에서 시작해 0으로). 제곱을 해서 처음에는 빨리, 끝에는 천천히 줄어들게 한다
		float rate = time / SHRINK_TIME;
		float remain = (1.f - rate) * (1.f - rate);
		return HOLD_RADIUS + (m_startRadius - HOLD_RADIUS) * remain;
	}

	if (time < SHRINK_TIME + SWELL_TIME)
	{
		// 2단계: 작은 원이 살짝 부푼다
		// rate * rate * (3 - 2 * rate)는 0에서 1로 가는데, 천천히 출발해서 천천히 멈추는 값이다
		float rate = (time - SHRINK_TIME) / SWELL_TIME;
		float smooth = rate * rate * (3.f - 2.f * rate);
		return HOLD_RADIUS + SWELL_SIZE * smooth;
	}

	// 3단계: 부푼 원이 0까지 닫힌다
	// 제곱을 해서 천천히 출발했다가 점점 빨라지게 한다 (탁 닫히는 느낌)
	float rate = (time - SHRINK_TIME - SWELL_TIME) / SNAP_TIME;
	rate = std::min(rate, 1.f);
	return (HOLD_RADIUS + SWELL_SIZE) * (1.f - rate * rate);
}

void IrisEffect::Render(HDC hdc)
{
	if (m_state == State::None)
		return;

	// 화면을 PIXEL_SIZE 높이의 가로줄로 나눠서, 줄마다 원 바깥 부분만 칠한다
	// 줄 단위로 끊어서 칠하기 때문에 원 테두리가 도트처럼 계단 모양이 된다
	Vec2 center = GetPos();
	HBRUSH brush = ::CreateSolidBrush(IRIS_COLOR);

	for (int y = 0; y < WINDOW_HEIGHT; y += PIXEL_SIZE)
	{
		// 이 줄의 가운데 높이가 원의 중심에서 세로로 얼마나 떨어져 있는지
		float dy = (y + PIXEL_SIZE / 2.f) - center.y;

		// 원보다 위나 아래에 있는 줄은 통째로 칠한다
		if (std::fabs(dy) >= m_radius)
		{
			RECT row = { 0, y, WINDOW_WIDTH, y + PIXEL_SIZE };
			::FillRect(hdc, &row, brush);
			continue;
		}

		// 원이 이 줄을 지나가는 폭의 절반 (피타고라스: 반지름² = 가로² + 세로²)
		float halfWidth = std::sqrt(m_radius * m_radius - dy * dy);

		// 원의 왼쪽 끝과 오른쪽 끝을 PIXEL_SIZE 칸에 맞춘다 (정수 나눗셈으로 나머지를 버림)
		int left = ((int)(center.x - halfWidth) / PIXEL_SIZE) * PIXEL_SIZE;
		int right = ((int)(center.x + halfWidth) / PIXEL_SIZE + 1) * PIXEL_SIZE;

		if (left > 0)
		{
			RECT leftRect = { 0, y, left, y + PIXEL_SIZE };
			::FillRect(hdc, &leftRect, brush);
		}
		if (right < WINDOW_WIDTH)
		{
			RECT rightRect = { right, y, WINDOW_WIDTH, y + PIXEL_SIZE };
			::FillRect(hdc, &rightRect, brush);
		}
	}

	// 만든 브러시는 다 쓰고 나서 지워 준다
	::DeleteObject(brush);
}

void IrisEffect::Close()
{
	if (m_state == State::Close)
		return;

	SetStartRadius();
	m_radius = m_startRadius;
	m_timer = 0.f;
	m_state = State::Close;
}

void IrisEffect::Open()
{
	// 완전히 닫힌 상태(반지름 0)에서 시작한다
	SetStartRadius();
	m_radius = 0.f;
	m_timer = 0.f;
	m_state = State::Open;
}

bool IrisEffect::IsClosed() const
{
	// 다 닫히고 까만 화면으로 잠깐 있는 시간까지 지났는지
	return m_state == State::Close && m_timer >= PLAY_TIME + BLACK_TIME;
}

void IrisEffect::SetStartRadius()
{
	// 원의 중심에서 가장 먼 화면 구석까지의 거리를 처음 반지름으로 잡는다
	// 그래야 그 크기일 때 화면이 하나도 가려지지 않는다
	Vec2 center = GetPos();
	float farX = std::max(center.x, WINDOW_WIDTH - center.x);
	float farY = std::max(center.y, WINDOW_HEIGHT - center.y);
	m_startRadius = std::sqrt(farX * farX + farY * farY);
}
