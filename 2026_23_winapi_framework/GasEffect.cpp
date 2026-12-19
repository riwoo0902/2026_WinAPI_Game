#include "pch.h"
#include "GasEffect.h"
#include "Texture.h"
#include "ResourceManager.h"

// ---- 반복 재생 ----
const int FRAME_COUNT = 16;             // 시트 한 줄의 칸 수
const float FRAME_TIME = 0.15f;         // 한 칸을 보여 주는 시간

// ---- 독가스 그림 (gas_cloud.bmp) ----
const int CLOUD_FRAME_SIZE = 80;        // 한 칸의 크기
const float CLOUD_BASE_RADIUS = 30.f;   // 그림 속 가스의 반지름
const float CLOUD_APPEAR_TIME = 0.5f;   // 생기는 데 걸리는 시간
const int CLOUD_ZORDER = -1;            // 같은 층 안에서 그리는 순서 (장판보다 위, 피격 파티클보다 아래)

// ---- 독 장판 그림 (gas_pool.bmp) ----
const int POOL_FRAME_SIZE = 40;
const float POOL_BASE_RADIUS = 15.f;
const float POOL_APPEAR_TIME = 0.6f;
const int POOL_ZORDER = -2;

// ---- 생길 때와 사라질 때 ----
const float APPEAR_START_SCALE = 0.3f;  // 생기기 시작할 때의 크기 (다 커졌을 때의 30%)
const float FADE_TIME = 0.8f;           // 지속 시간이 끝난 뒤 옅어지며 사라지는 시간
const float MAX_ALPHA = 255.f;          // 가장 진할 때의 전체 진하기

void GasEffect::Play(float radius, float duration, bool isPool)
{
	// 독가스인지 독 장판인지에 따라 그림과 숫자를 고른다
	float baseRadius = 0.f;
	if (isPool)
	{
		m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"GasPool");
		m_frameSize = POOL_FRAME_SIZE;
		m_appearTime = POOL_APPEAR_TIME;
		baseRadius = POOL_BASE_RADIUS;
		SetZOrder(POOL_ZORDER);
	}
	else
	{
		m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"GasCloudSheet");
		m_frameSize = CLOUD_FRAME_SIZE;
		m_appearTime = CLOUD_APPEAR_TIME;
		baseRadius = CLOUD_BASE_RADIUS;
		SetZOrder(CLOUD_ZORDER);
	}

	// 그림 속 가스의 반지름이 실제 범위(radius)와 같아지도록 그리는 크기를 정한다
	// 예) 범위가 60이고 그림 속 반지름이 30이면 2배로 그린다
	m_drawSize = m_frameSize * (radius / baseRadius);

	m_duration = duration;
	m_timer = 0.f;

	// 여러 개가 똑같이 움직이지 않게, 시작하는 칸을 무작위로 정한다
	m_startFrame = rand() % FRAME_COUNT;
}

void GasEffect::Update()
{
	m_timer += fDT;

	// 지속 시간이 끝나고, 옅어지는 시간까지 지나면 사라진다
	if (m_timer >= m_duration + FADE_TIME)
		Destroy();
}

void GasEffect::Render(HDC hdc)
{
	if (m_texture == nullptr)
		return;

	// 흐른 시간을 한 칸의 시간으로 나누면 지금까지 넘긴 칸 수가 나온다
	// 칸 수(16)로 나눈 나머지를 쓰면 15번 다음에 다시 0번으로 돌아가서 계속 반복된다
	int frame = ((int)(m_timer / FRAME_TIME) + m_startFrame) % FRAME_COUNT;

	// 이 오브젝트의 위치가 그림의 한가운데에 오도록 그릴 자리를 구한다
	float size = m_drawSize * GetScaleRate();
	RECT rt = Utils::MakeRect(GetPos(), { size, size });

	// 이 그림은 분홍색 투명색이 아니라 픽셀마다 투명도(알파)가 들어 있어서
	// TransparentBlt가 아니라 AlphaBlend로 그려야 한다
	// AC_SRC_ALPHA : 그림에 들어 있는 픽셀별 투명도를 쓴다는 표시
	// 세 번째 값   : 그림 전체에 한 번 더 곱하는 진하기 (0이면 안 보이고 255면 그대로)
	BLENDFUNCTION bf = { AC_SRC_OVER, 0, GetAlpha(), AC_SRC_ALPHA };
	::AlphaBlend(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
		m_texture->GetTextureDC(), m_frameSize * frame, 0, m_frameSize, m_frameSize, bf);
}

float GasEffect::GetScaleRate() const
{
	// 다 생긴 뒤에는 원래 크기 그대로 (사라질 때도 크기는 그대로 둔다)
	if (m_timer >= m_appearTime)
		return 1.f;

	// 생기는 동안에는 30%에서 100%까지 일정한 속도로 커진다
	float rate = m_timer / m_appearTime;
	return APPEAR_START_SCALE + (1.f - APPEAR_START_SCALE) * rate;
}

BYTE GasEffect::GetAlpha() const
{
	// 생기는 동안 : 0에서 255까지 진해진다
	if (m_timer < m_appearTime)
		return (BYTE)(MAX_ALPHA * (m_timer / m_appearTime));

	// 지속 시간 동안 : 가장 진한 상태
	if (m_timer < m_duration)
		return (BYTE)MAX_ALPHA;

	// 지속 시간이 끝난 뒤 : 255에서 0까지 옅어진다
	float rate = (m_timer - m_duration) / FADE_TIME;
	rate = std::min(rate, 1.f);
	return (BYTE)(MAX_ALPHA * (1.f - rate));
}
