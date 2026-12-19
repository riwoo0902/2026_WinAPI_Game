#include "pch.h"
#include "GoldUI.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "CurrencyManager.h"

// 다른 그림들처럼 2배로 키워서 그린다
const float PIXEL_SCALE = 2.f;
// 숫자 그림(gold_digits.bmp)은 0부터 9까지가 가로로 나란히 있고, 한 칸의 크기가 아래와 같다
const int DIGIT_WIDTH = 7;
const int DIGIT_HEIGHT = 9;
const float TEXT_GAP = 8.f;   // 아이콘과 숫자 사이의 간격

GoldUI::GoldUI()
{
	m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(L"GoldIcon");
	m_digitTex = GET_SINGLE(ResourceManager)->GetTexture(L"GoldDigits");

	if (m_iconTex != nullptr)
		SetSize(Vec2(m_iconTex->GetWidth(), m_iconTex->GetHeight()) * PIXEL_SCALE);
}

void GoldUI::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_iconTex, GetPos(), GetSize());

	if (m_digitTex == nullptr)
		return;

	// 골드를 글자로 바꿔서 한 자리씩 그린다. 예) 1250 -> L"1250"
	long long gold = GET_SINGLE(CurrencyManager)->Get(CurrencyType::Gold);
	wstring number = std::to_wstring(gold);

	int width = (int)(DIGIT_WIDTH * PIXEL_SCALE);     // 화면에서 숫자 한 칸의 가로
	int height = (int)(DIGIT_HEIGHT * PIXEL_SCALE);   // 화면에서 숫자 한 칸의 세로

	// 숫자는 아이콘 바로 오른쪽에서 시작하고, 세로 가운데를 아이콘과 맞춘다
	int x = (int)(GetPos().x + GetSize().x / 2.f + TEXT_GAP);
	int y = (int)(GetPos().y - height / 2.f);

	for (int i = 0; i < (int)number.size(); ++i)
	{
		// 글자 '0'을 빼면 숫자 0 ~ 9가 되고, 숫자 그림에서 그 번호의 칸을 잘라 그린다
		// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
		int digit = number[i] - L'0';
		::TransparentBlt(hdc, x, y, width, height,
			m_digitTex->GetTextureDC(), digit * DIGIT_WIDTH, 0, DIGIT_WIDTH, DIGIT_HEIGHT, RGB(255, 0, 255));

		x += width;
	}
}
