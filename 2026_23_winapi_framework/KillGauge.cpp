#include "pch.h"
#include "KillGauge.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Scene.h"

// 막대 틀 그림(gauge_frame.bmp). 다른 그림들처럼 2배로 키워서 그린다
const float PIXEL_SCALE = 2.f;
const float FRAME_WIDTH = 204.f;
const float FRAME_HEIGHT = 14.f;
const float INNER_WIDTH = 196.f;                  // 틀 안에서 칸이 들어가는 홈의 가로
const float INNER_HEIGHT = 6.f;                   // 홈의 세로
const float CELL_GAP = 2.f;                       // 칸과 칸 사이의 틈 (화면 픽셀)
const float MIN_CELL_WIDTH = 8.f;                 // 칸이 이보다 좁아지면 틈 없이 이어서 그린다

const COLORREF CELL_COLOR = RGB(120, 220, 90);    // 찬 칸의 색
const COLORREF CELL_LIGHT_COLOR = RGB(190, 245, 150);   // 칸 맨 윗줄의 밝은 색
const COLORREF CELL_DARK_COLOR = RGB(70, 160, 70);      // 칸 맨 아랫줄의 어두운 색
const COLORREF FLASH_COLOR = RGB(255, 255, 255);  // 방금 찬 칸이 잠깐 빛나는 색

// 칸이 하나 찼을 때의 반응
const float TICK_FLASH_TIME = 0.08f;              // 방금 찬 칸이 하얗게 빛나는 시간
const float TICK_BUMP_TIME = 0.05f;               // 막대가 살짝 커져 있는 시간
const float TICK_BUMP_SCALE = 1.06f;
const float TICK_SHAKE = 1.f;                     // 화면 흔들림의 기본 세기
const float TICK_SHAKE_STEP = 0.3f;               // 이어서 찰수록 더해지는 세기
const float TICK_SHAKE_MAX = 5.f;
const float TICK_SHAKE_TIME = 0.08f;

// 알갱이
const float POP_OUT_TIME = 0.18f;                 // 죽은 자리에서 튀어나오는 시간
const float WAIT_TIME = 0.15f;                    // 튀어나온 뒤 최소한 이만큼은 떠 있는다
const float FLY_TIME = 0.2f;                      // 막대까지 날아가는 시간
const float HOVER_RANGE_X = 30.f;                 // 튀어나오는 거리 (좌우)
const float HOVER_MIN_Y = 10.f;                   // 튀어나오는 거리 (위쪽, 최소)
const float HOVER_MAX_Y = 40.f;                   // 튀어나오는 거리 (위쪽, 최대)
const float DEPART_GAP_MAX = 0.07f;               // 알갱이가 출발하는 간격 (처음)
const float DEPART_GAP_STEP = 0.006f;             // 이어서 출발할 때마다 간격이 이만큼 줄어든다
const float DEPART_GAP_MIN = 0.016f;              // 간격은 이보다 짧아지지 않는다
const float ORB_SIZE = 4.f;                       // 알갱이는 꾸밈 없이 작은 네모(픽셀) 하나로 그린다
const COLORREF ORB_COLOR = RGB(190, 245, 150);

// 막대가 바뀌는 연출. 시간은 연출을 시작한 순간부터 잰다
const float SWELL_TIME = 0.15f;                   // 1. 여기까지 : 가득 찬 막대가 밝아지며 부푼다
const float SWELL_SIZE = 0.12f;                   //    부풀 때 커지는 정도 (0.12 = 12%)
const COLORREF SWELL_COLOR = RGB(225, 250, 210);  //    부푸는 동안의 칸 색
const float POP_START_TIME = SWELL_TIME;          // 2. 부푼 막대가 사라지자마자 새 막대가 나타나기 시작한다
const float POP_STEP_TIME = 0.05f;                //    한 단계의 시간
const int POP_STEP_COUNT = 6;
// 단계마다 새 막대를 그리는 배율. 작게 시작해서 크게 튀었다가 제 크기로 돌아온다
const float POP_SCALES[POP_STEP_COUNT] = { 0.3f, 0.8f, 1.3f, 1.15f, 0.95f, 1.f };

// 한 번에 아주 많이 잡아서 라운드가 연달아 넘어갈 때는 넘어갈 때마다 화면이 더 세게 흔들린다
const int CHAIN_MAX = 4;                          // 이 횟수까지만 세진다
const float BURST_SHAKE = 6.f;                    // 터질 때 화면 흔들림의 세기
const float BURST_SHAKE_STEP = 4.f;
const float BURST_SHAKE_TIME = 0.3f;
const float HIT_STOP_TIME = 0.06f;                // 두 번째 터짐부터 게임이 잠깐 멈추는 시간

// 새 막대 아래에 잠깐 나오는 "ROUND N" 글씨 (round_text.bmp, round_digits.bmp)
const int ROUND_TEXT_WIDTH = 90;                  // "ROUND" 글씨의 가로
const int ROUND_TEXT_HEIGHT = 24;                 // 글씨와 숫자의 세로
const int ROUND_DIGIT_WIDTH = 18;                 // 숫자 한 칸의 가로. "ROUND"와 숫자 사이도 이만큼 띄운다
const float LABEL_SCALE = 1.f;                    // 글씨는 키우지 않고 그림 크기 그대로 작게 쓴다
const float LABEL_OFFSET_Y = 34.f;                // 막대 가운데에서 글씨 가운데까지의 거리
const float LABEL_TIME = 0.9f;                    // 글씨가 보이는 시간

vector<Vec2> KillGauge::s_reports;

// min부터 max 사이의 무작위 소수를 돌려준다
// rand() % 1001 은 0 ~ 1000 이니까 1000으로 나누면 0 ~ 1 이 된다
float RandomRange(float min, float max)
{
	float rate = (rand() % 1001) / 1000.f;
	return min + (max - min) * rate;
}

KillGauge::KillGauge()
{
	// 지난 전투에서 남은 기록이 있으면 버린다
	s_reports.clear();
	// 글씨가 처음부터 나오지 않게, 이미 다 보여 준 것으로 해 둔다
	m_labelTimer = LABEL_TIME;
}

void KillGauge::ReportKill(Vec2 pos)
{
	s_reports.push_back(pos);
}

void KillGauge::Start(int target)
{
	m_killCount = 0;
	m_killTarget = target;
	m_nexts.clear();
	m_current = 0;
	m_target = target;
	m_round = 1;
	m_orbs.clear();
	s_reports.clear();
	m_isBurst = false;
	m_chain = 0;
}

void KillGauge::NextRound(int target, int round)
{
	// 목표보다 더 잡은 수는 버리지 않고 다음 라운드로 넘긴다
	m_killCount -= m_killTarget;
	m_killTarget = target;
	m_nexts.push_back({ target, round });
}

void KillGauge::NextGauge(int target, int round)
{
	// 터지기 직전 막대의 칸 수를 기억해 두고, 새 막대의 값으로 바꾼다
	m_burstTarget = m_target;
	m_target = target;
	m_current = 0;
	m_round = round;

	m_isBurst = true;
	m_burstTimer = 0.f;
	// 글씨는 새 막대가 나타나는 시점에 같이 나온다 (작게, 잠깐만)
	// 타이머를 0보다 작게 시작해서, 0이 될 때까지가 기다리는 시간이 되게 한다
	m_labelTimer = -POP_START_TIME;

	// 연달아 넘어갈수록 화면이 세게 흔들린다
	m_chain = std::min(m_chain + 1, CHAIN_MAX);
	int level = m_chain - 1;   // 첫 번째가 0

	float shake = BURST_SHAKE + BURST_SHAKE_STEP * level;
	GET_SINGLE(SceneManager)->GetCurScene()->CameraShake({ shake, shake }, BURST_SHAKE_TIME);

	// 두 번째부터는 게임이 아주 잠깐 멈춰서 묵직하게 느껴지게 한다
	if (level >= 1)
		Time::HitStop(HIT_STOP_TIME);
}

void KillGauge::Update()
{
	m_tickTimer += fDT;
	m_labelTimer += fDT;

	TakeReports();
	FinishOldOrbs();
	UpdateOrbs();

	if (m_isBurst)
	{
		m_burstTimer += fDT;

		// 새 막대가 마지막 단계까지 나타났으면 연출을 끝낸다
		if (m_burstTimer >= POP_START_TIME + POP_STEP_TIME * POP_STEP_COUNT)
			m_isBurst = false;
		return;
	}

	DepartOrb();

	// 알갱이가 하나도 안 남았으면 이어지던 흐름이 끊긴 것이다
	if (m_orbs.empty())
	{
		m_streak = 0;
		m_chain = 0;
	}

	// 막대가 꽉 찼으면 이미 넘어간 라운드의 막대로 바꾼다
	if (IsFull() && !m_nexts.empty())
		OpenNextGauge();
}

void KillGauge::OpenNextGauge()
{
	NextInfo next = m_nexts.front();
	m_nexts.erase(m_nexts.begin());
	NextGauge(next.target, next.round);
}

void KillGauge::FinishOldOrbs()
{
	// 새 알갱이가 나오면 앞의 알갱이는 연출을 기다리지 않고 바로 칸을 채운다
	// 그래서 날아가는 알갱이는 항상 맨 마지막 하나뿐이고, 몰아서 잡아도 막대가 밀리지 않는다
	while (m_orbs.size() > 1)
	{
		if (m_current >= m_target)
		{
			// 막대가 꽉 찼는데 다음 라운드가 아직 안 정해졌으면, 정해진 뒤에 이어서 채운다
			if (m_nexts.empty())
				return;
			OpenNextGauge();
		}

		++m_streak;
		Arrive();
		m_orbs.erase(m_orbs.begin());
	}
}

void KillGauge::TakeReports()
{
	// 슬라임이 적어 두고 간 위치마다 알갱이를 하나씩 만든다
	Vec2 cameraPos = GET_SINGLE(SceneManager)->GetCurScene()->cameraPos;

	for (Vec2 pos : s_reports)
	{
		Orb orb;
		orb.state = OrbState::PopOut;
		// 슬라임은 카메라를 따라 움직이는 세계에 있고 막대는 화면에 고정돼 있어서
		// 카메라 위치를 빼 화면에서의 위치로 바꾼다
		orb.start = pos - cameraPos;
		// 죽은 자리에서 좌우 아무 쪽, 조금 위로 튀어나온다
		orb.hover.x = orb.start.x + RandomRange(-HOVER_RANGE_X, HOVER_RANGE_X);
		orb.hover.y = orb.start.y - RandomRange(HOVER_MIN_Y, HOVER_MAX_Y);
		orb.target = orb.hover;
		orb.timer = 0.f;

		m_orbs.push_back(orb);
	}

	m_killCount += (int)s_reports.size();
	s_reports.clear();
}

void KillGauge::UpdateOrbs()
{
	// 도착한 알갱이는 목록에서 빼야 해서, 뺐을 때는 번호를 올리지 않는다
	int i = 0;
	while (i < (int)m_orbs.size())
	{
		Orb& orb = m_orbs[i];
		orb.timer += fDT;

		// 다 튀어나왔으면 기다리는 상태로 바꾼다
		if (orb.state == OrbState::PopOut && orb.timer >= POP_OUT_TIME)
		{
			orb.state = OrbState::Wait;
			orb.timer = 0.f;
		}

		// 막대에 닿았으면 칸을 하나 채우고 사라진다
		if (orb.state == OrbState::Fly && orb.timer >= FLY_TIME)
		{
			Arrive();
			m_orbs.erase(m_orbs.begin() + i);
			continue;
		}

		++i;
	}
}

void KillGauge::DepartOrb()
{
	m_departTimer -= fDT;
	if (m_departTimer > 0.f)
		return;

	// 지금 날아가는 중인 알갱이 수
	int flyCount = 0;
	for (const Orb& orb : m_orbs)
	{
		if (orb.state == OrbState::Fly)
			++flyCount;
	}

	// 날아가는 것까지 닿으면 막대가 다 차는 경우에는 더 보내지 않는다
	// 남은 알갱이는 떠서 기다렸다가 다음 막대로 들어간다
	if (m_current + flyCount >= m_target)
		return;

	// 충분히 떠 있었던 알갱이를 하나 골라 출발시킨다 (먼저 생긴 것부터)
	for (Orb& orb : m_orbs)
	{
		if (orb.state != OrbState::Wait || orb.timer < WAIT_TIME)
			continue;

		orb.state = OrbState::Fly;
		orb.timer = 0.f;
		// 이 알갱이가 채울 칸으로 날아간다
		orb.target = GetCellPos(m_current + flyCount);

		// 이어서 출발할수록 다음 출발까지의 간격이 짧아져서 점점 빠르게 몰아친다
		++m_streak;
		m_departTimer = std::max(DEPART_GAP_MAX - DEPART_GAP_STEP * m_streak, DEPART_GAP_MIN);
		return;
	}
}

void KillGauge::Arrive()
{
	++m_current;
	m_tickTimer = 0.f;

	// 이어서 많이 찰수록 화면이 조금씩 더 세게 흔들린다
	float shake = std::min(TICK_SHAKE + TICK_SHAKE_STEP * m_streak, TICK_SHAKE_MAX);
	GET_SINGLE(SceneManager)->GetCurScene()->CameraShake({ shake, shake }, TICK_SHAKE_TIME);
}

Vec2 KillGauge::GetOrbPos(const Orb& orb, float rate) const
{
	// rate는 지금 상태에서의 진행률(0 ~ 1)
	rate = std::max(rate, 0.f);
	rate = std::min(rate, 1.f);

	// 튀어나오는 중 : 처음엔 빠르고 끝에서 느려진다
	if (orb.state == OrbState::PopOut)
	{
		float ease = 1.f - (1.f - rate) * (1.f - rate);
		return orb.start + (orb.hover - orb.start) * ease;
	}

	// 날아가는 중 : 세 번 곱하면 처음엔 거의 안 움직이다가 끝에서 확 빨려 들어간다
	if (orb.state == OrbState::Fly)
	{
		float fast = rate * rate * rate;
		return orb.hover + (orb.target - orb.hover) * fast;
	}

	return orb.hover;
}

Vec2 KillGauge::GetCellPos(int index) const
{
	// index번째 칸의 한가운데 위치 (0번이 맨 왼쪽)
	index = std::min(index, m_target - 1);

	float innerWidth = INNER_WIDTH * PIXEL_SCALE;
	float cellWidth = innerWidth / m_target;

	Vec2 pos = GetPos();
	pos.x = pos.x - innerWidth / 2.f + cellWidth * (index + 0.5f);
	return pos;
}

void KillGauge::Render(HDC hdc)
{
	if (!m_isBurst)
	{
		// 평소. 칸이 막 찼을 때만 막대가 살짝 커진다
		float scale = 1.f;
		if (m_tickTimer < TICK_BUMP_TIME)
			scale = TICK_BUMP_SCALE;

		RenderGauge(hdc, scale, m_current, m_target, false);
	}
	else if (m_burstTimer < SWELL_TIME)
	{
		// 1. 가득 찬 막대가 밝아지며 부푼다
		float rate = m_burstTimer / SWELL_TIME;
		RenderGauge(hdc, 1.f + SWELL_SIZE * rate, m_burstTarget, m_burstTarget, true);
	}
	else
	{
		// 2. 부푼 막대가 사라지고 새 막대가 팝 하고 나타난다
		if (m_burstTimer >= POP_START_TIME)
		{
			int step = (int)((m_burstTimer - POP_START_TIME) / POP_STEP_TIME);
			if (step > POP_STEP_COUNT - 1)
				step = POP_STEP_COUNT - 1;

			RenderGauge(hdc, POP_SCALES[step], m_current, m_target, false);
		}
	}

	RenderRoundText(hdc);
	RenderOrbs(hdc);
}

void KillGauge::RenderGauge(HDC hdc, float scale, int count, int target, bool isBright)
{
	Vec2 pos = GetPos();
	// 그림 1픽셀이 화면에서 차지하는 크기. 여기에 배율을 곱해 두면 가운데를 기준으로 커지거나 작아진다
	float unit = PIXEL_SCALE * scale;

	// 1. 틀
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(L"GaugeFrame"),
		pos, { FRAME_WIDTH * unit, FRAME_HEIGHT * unit });

	// 2. 칸. 틀 안쪽 홈을 목표 수만큼 똑같이 나눈다
	float innerLeft = pos.x - INNER_WIDTH * unit / 2.f;
	float innerTop = pos.y - INNER_HEIGHT * unit / 2.f;
	float innerHeight = INNER_HEIGHT * unit;
	float cellWidth = INNER_WIDTH * unit / target;

	// 목표 수가 많아서 칸이 너무 좁아지면 틈을 없애고 하나의 막대처럼 그린다
	float gap = CELL_GAP;
	if (cellWidth < MIN_CELL_WIDTH)
		gap = 0.f;

	HBRUSH mainBrush = ::CreateSolidBrush(isBright ? SWELL_COLOR : CELL_COLOR);
	HBRUSH lightBrush = ::CreateSolidBrush(isBright ? SWELL_COLOR : CELL_LIGHT_COLOR);
	HBRUSH darkBrush = ::CreateSolidBrush(isBright ? SWELL_COLOR : CELL_DARK_COLOR);
	HBRUSH flashBrush = ::CreateSolidBrush(FLASH_COLOR);

	// 방금 찬 칸(맨 오른쪽 칸)은 잠깐 하얗게 빛난다
	bool isFlash = !isBright && m_tickTimer < TICK_FLASH_TIME;

	for (int i = 0; i < count; ++i)
	{
		RECT cell;
		cell.left = (LONG)(innerLeft + cellWidth * i);
		cell.right = (LONG)(innerLeft + cellWidth * (i + 1) - gap);
		cell.top = (LONG)innerTop;
		cell.bottom = (LONG)(innerTop + innerHeight);

		if (isFlash && i == count - 1)
		{
			::FillRect(hdc, &cell, flashBrush);
			continue;
		}

		::FillRect(hdc, &cell, mainBrush);

		// 맨 윗줄은 밝게, 맨 아랫줄은 어둡게 칠해서 볼록해 보이게 한다
		RECT light = cell;
		light.bottom = cell.top + (LONG)unit;
		::FillRect(hdc, &light, lightBrush);

		RECT dark = cell;
		dark.top = cell.bottom - (LONG)unit;
		::FillRect(hdc, &dark, darkBrush);
	}

	// 만든 브러시는 다 쓰고 나서 지워 준다
	::DeleteObject(mainBrush);
	::DeleteObject(lightBrush);
	::DeleteObject(darkBrush);
	::DeleteObject(flashBrush);
}

void KillGauge::RenderOrbs(HDC hdc)
{
	HBRUSH brush = ::CreateSolidBrush(ORB_COLOR);

	for (const Orb& orb : m_orbs)
	{
		// 지금 상태에서 얼마나 진행됐는지. 기다리는 중에는 위치가 안 바뀌니 0으로 둔다
		float rate = 0.f;
		if (orb.state == OrbState::PopOut)
			rate = orb.timer / POP_OUT_TIME;
		else if (orb.state == OrbState::Fly)
			rate = orb.timer / FLY_TIME;

		RECT rt = Utils::MakeRect(GetOrbPos(orb, rate), { ORB_SIZE, ORB_SIZE });
		::FillRect(hdc, &rt, brush);
	}

	// 만든 브러시는 다 쓰고 나서 지워 준다
	::DeleteObject(brush);
}

void KillGauge::RenderRoundText(HDC hdc)
{
	// 새 막대가 나타나기 전(타이머가 0보다 작을 때)과 다 보여 준 뒤에는 그리지 않는다
	if (m_labelTimer < 0.f || m_labelTimer >= LABEL_TIME)
		return;

	Texture* textTex = GET_SINGLE(ResourceManager)->GetTexture(L"RoundText");
	Texture* digitTex = GET_SINGLE(ResourceManager)->GetTexture(L"RoundDigits");
	if (textTex == nullptr || digitTex == nullptr)
		return;

	// 튀는 연출 없이 정해진 크기로 조용히 나왔다가 사라진다
	float scale = LABEL_SCALE;

	// 라운드 숫자를 글자로 바꿔서 한 자리씩 그린다 (10라운드부터는 두 자리)
	wstring number = std::to_wstring(m_round);
	int digitCount = (int)number.size();

	// "ROUND" + 한 칸 띄움 + 숫자들 전체가 막대 아래 가운데에 오도록 왼쪽 위 위치를 잡는다
	float totalWidth = (ROUND_TEXT_WIDTH + ROUND_DIGIT_WIDTH + ROUND_DIGIT_WIDTH * digitCount) * scale;
	float height = ROUND_TEXT_HEIGHT * scale;
	float x = GetPos().x - totalWidth / 2.f;
	float y = GetPos().y + LABEL_OFFSET_Y - height / 2.f;

	// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
	::TransparentBlt(hdc, (int)x, (int)y, (int)(ROUND_TEXT_WIDTH * scale), (int)height,
		textTex->GetTextureDC(), 0, 0, ROUND_TEXT_WIDTH, ROUND_TEXT_HEIGHT, RGB(255, 0, 255));
	x += (ROUND_TEXT_WIDTH + ROUND_DIGIT_WIDTH) * scale;

	for (int i = 0; i < digitCount; ++i)
	{
		// 글자 '0'을 빼면 숫자 0 ~ 9가 되고, 숫자 그림에서 그 번호의 칸을 잘라 그린다
		int digit = number[i] - L'0';
		::TransparentBlt(hdc, (int)x, (int)y, (int)(ROUND_DIGIT_WIDTH * scale), (int)height,
			digitTex->GetTextureDC(), digit * ROUND_DIGIT_WIDTH, 0, ROUND_DIGIT_WIDTH, ROUND_TEXT_HEIGHT, RGB(255, 0, 255));
		x += ROUND_DIGIT_WIDTH * scale;
	}
}
