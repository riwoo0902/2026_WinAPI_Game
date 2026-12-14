#include "pch.h"
#include "RoundIntro.h"
#include "Core.h"
#include "Texture.h"
#include "ResourceManager.h"

// ---- 시간 (연출을 시작한 뒤로 흐른 초) ----
const float ZOOM_HOLD_TIME = 0.3f;    // 여기까지는 크게 확대한 채로 멈춰 있는다
const float ZOOM_END_TIME = 1.7f;     // 여기까지 멀어져서 평소 크기가 된다
const float FADE_START_TIME = 2.f;    // 여기부터 어두운 판과 글씨가 옅어지기 시작한다
const float END_TIME = 2.6f;          // 여기서 연출이 끝난다

// ---- 확대 ----
const float START_ZOOM = 3.f;         // 처음 배율
const float END_ZOOM = 1.f;           // 평소 배율

// ---- 어두운 판 ----
const COLORREF DIM_COLOR = RGB(16, 18, 40);
const BYTE DIM_ALPHA = 110;           // 불투명도 43% (255가 완전히 덮는 값이라 255 x 0.43)

// ---- 글씨 (그림 파일 안에서의 크기) ----
const int TEXT_WIDTH = 90;            // "ROUND" 글씨의 가로
const int TEXT_HEIGHT = 24;           // 글씨와 숫자의 세로
const int DIGIT_WIDTH = 18;           // 숫자 한 칸의 가로. "ROUND"와 숫자 사이도 이만큼 띄운다
const int TEXT_SCALE = 2;             // 다른 스프라이트와 같은 확대 배율

RoundIntro::RoundIntro()
{
	m_textTex = GET_SINGLE(ResourceManager)->GetTexture(L"RoundText");
	m_digitTex = GET_SINGLE(ResourceManager)->GetTexture(L"RoundDigits");
}

void RoundIntro::Update()
{
	if (!m_isPlaying)
		return;

	m_timer += fDT;
	if (m_timer >= END_TIME)
		m_isPlaying = false;
}

void RoundIntro::Render(HDC hdc)
{
	if (!m_isPlaying)
		return;

	// 1. 지금까지 그려진 게임 화면을 확대한다
	float zoom = GetZoom();
	if (zoom > END_ZOOM)
		ZoomScreen(hdc, zoom);

	// 2. 확대한 화면 위에 어두운 판을 덮는다
	float fade = GetFade();
	Utils::DrawAlpha(hdc, { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 }, { WINDOW_WIDTH, WINDOW_HEIGHT },
		DIM_COLOR, (BYTE)(DIM_ALPHA * fade));

	// 3. 그 위에 글씨를 쓴다. 어두운 판과 같은 비율로 옅어진다
	DrawRoundText(hdc, (BYTE)(255 * fade));
}

void RoundIntro::Play(int round)
{
	m_round = round;
	m_timer = 0.f;
	m_isPlaying = true;
}

float RoundIntro::GetZoom() const
{
	if (m_timer < ZOOM_HOLD_TIME)
		return START_ZOOM;
	if (m_timer >= ZOOM_END_TIME)
		return END_ZOOM;

	// 멀어지는 구간에서 얼마나 진행됐는지 (0에서 1)
	float t = (m_timer - ZOOM_HOLD_TIME) / (ZOOM_END_TIME - ZOOM_HOLD_TIME);

	// 1 - (1 - t)를 세 번 곱한 값: 처음엔 빨리 변하고 끝에서 느려진다
	float e = 1.f - (1.f - t) * (1.f - t) * (1.f - t);

	// e가 0이면 처음 배율, 1이면 평소 배율
	return START_ZOOM - (START_ZOOM - END_ZOOM) * e;
}

float RoundIntro::GetFade() const
{
	// 얼마나 진하게 그릴지 (1이면 그대로, 0이면 안 보임)
	if (m_timer < FADE_START_TIME)
		return 1.f;

	// 옅어지는 구간에서는 일정한 속도로 1에서 0까지 줄어든다
	float t = (m_timer - FADE_START_TIME) / (END_TIME - FADE_START_TIME);
	return std::clamp(1.f - t, 0.f, 1.f);
}

void RoundIntro::ZoomScreen(HDC hdc, float zoom)
{
	// 화면 가운데에서 (화면 크기 / 배율)만큼만 잘라 낸다. 3배면 가운데 1/3만
	int srcWidth = (int)(WINDOW_WIDTH / zoom);
	int srcHeight = (int)(WINDOW_HEIGHT / zoom);
	int srcX = (WINDOW_WIDTH - srcWidth) / 2;
	int srcY = (WINDOW_HEIGHT - srcHeight) / 2;

	// 자기 자신 위에 바로 늘려 그리면 그림이 깨져서, 임시 버퍼에 먼저 늘려 담은 뒤 다시 가져온다
	HDC temp = GET_SINGLE(Core)->GetTempDC();

	// COLORONCOLOR: 늘릴 때 색을 섞지 않고 그대로 복사해서 도트가 뭉개지지 않는다
	::SetStretchBltMode(temp, COLORONCOLOR);
	::StretchBlt(temp, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT,
		hdc, srcX, srcY, srcWidth, srcHeight, SRCCOPY);
	::BitBlt(hdc, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, temp, 0, 0, SRCCOPY);
}

void RoundIntro::DrawRoundText(HDC hdc, BYTE alpha)
{
	if (m_textTex == nullptr || m_digitTex == nullptr)
		return;

	// 라운드 번호를 글자로 바꾼다. 12라면 "12", 글자 수가 곧 자릿수
	wstring number = std::to_wstring(m_round);
	int digitCount = (int)number.length();

	// 전체 가로 길이 = "ROUND" + 빈 칸 하나 + 숫자 칸들. 이걸로 화면 정가운데에 오는 시작 위치를 구한다
	int totalWidth = (TEXT_WIDTH + DIGIT_WIDTH + DIGIT_WIDTH * digitCount) * TEXT_SCALE;
	int x = (WINDOW_WIDTH - totalWidth) / 2;

	DrawPart(hdc, m_textTex, 0, TEXT_WIDTH, x, alpha);
	x += (TEXT_WIDTH + DIGIT_WIDTH) * TEXT_SCALE;

	for (int i = 0; i < digitCount; ++i)
	{
		// 글자 '0'~'9'에서 '0'을 빼면 숫자 0~9가 되고, 그 숫자가 시트에서 몇 번째 칸인지다
		int digit = number[i] - L'0';
		DrawPart(hdc, m_digitTex, digit * DIGIT_WIDTH, DIGIT_WIDTH, x, alpha);
		x += DIGIT_WIDTH * TEXT_SCALE;
	}
}

void RoundIntro::DrawPart(HDC hdc, Texture* tex, int srcX, int srcWidth, int destX, BYTE alpha)
{
	// Utils::DrawTextureAlpha와 같은 방식인데, 그림 전체가 아니라 가로로 일부(srcX부터 srcWidth만큼)만 그린다
	int width = srcWidth * TEXT_SCALE;
	int height = TEXT_HEIGHT * TEXT_SCALE;
	int destY = (WINDOW_HEIGHT - height) / 2;

	HDC temp = GET_SINGLE(Core)->GetTempDC();

	// 그릴 자리의 지금 화면을 임시 버퍼에 복사하고
	::BitBlt(temp, 0, 0, width, height, hdc, destX, destY, SRCCOPY);
	// 그 위에 글씨를 분홍색만 빼고 올린 다음
	::TransparentBlt(temp, 0, 0, width, height,
		tex->GetTextureDC(), srcX, 0, srcWidth, TEXT_HEIGHT, RGB(255, 0, 255));
	// 글씨가 올라간 그림을 alpha만큼만 섞어서 화면에 되돌린다 (alpha가 작을수록 글씨가 옅다)
	BLENDFUNCTION bf = { AC_SRC_OVER, 0, alpha, 0 };
	::AlphaBlend(hdc, destX, destY, width, height, temp, 0, 0, width, height, bf);
}
