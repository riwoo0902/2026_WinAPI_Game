#include "pch.h"
#include "Texture.h"
#include "Core.h"
#include <assert.h>

void Texture::Load(const wstring& filePath)
{
	m_hBit = (HBITMAP)::LoadImage(nullptr, filePath.c_str(), IMAGE_BITMAP,
		0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);

	assert(m_hBit);

	m_hDC = ::CreateCompatibleDC(GET_SINGLE(Core)->GetMainDC());
	::SelectObject(m_hDC, m_hBit);
	::GetObject(m_hBit, sizeof(BITMAP), &m_bitInfo);
	CreateMask();
	CreateFlipped();
}

void Texture::CreateMask()
{
	m_hMaskBit = ::CreateBitmap(m_bitInfo.bmWidth, m_bitInfo.bmHeight, 1, 1, nullptr);
	HDC maskDC = ::CreateCompatibleDC(m_hDC);
	HBITMAP oldMask = (HBITMAP)::SelectObject(maskDC, m_hMaskBit);

	COLORREF oldBkColor = ::SetBkColor(m_hDC, RGB(255, 0, 255));
	::BitBlt(maskDC, 0, 0, m_bitInfo.bmWidth, m_bitInfo.bmHeight,
		m_hDC, 0, 0, NOTSRCCOPY);
	::SetBkColor(m_hDC, oldBkColor);

	//마스크만 남기고 dc는 삭제한다.
	SelectObject(maskDC, oldMask);

	DeleteDC(maskDC);
}

void Texture::CreateFlipped()
{
	int w = GetWidth();
	int h = GetHeight();
	HDC mainDC = GET_SINGLE(Core)->GetMainDC();
	m_hFlipBit = ::CreateCompatibleBitmap(mainDC, w, h);
	m_hFlipDC = ::CreateCompatibleDC(mainDC);
	::SelectObject(m_hFlipDC, m_hFlipBit);


	for (int x = 0; x < w; ++x)
	{
		::BitBlt(m_hFlipDC, w - 1 - x, 0, 1, h,
			m_hDC, x, 0, SRCCOPY);
	}
}

void Texture::MakeGray()
{
	// 이미 만들어 둔 그림이면 다시 만들지 않는다
	if (m_hGrayDC != nullptr)
		return;

	int w = GetWidth();
	int h = GetHeight();

	// 원본과 같은 크기의 빈 도화지를 하나 만든다 (좌우 거울 판을 만들 때와 같은 방법)
	HDC mainDC = GET_SINGLE(Core)->GetMainDC();
	m_hGrayBit = ::CreateCompatibleBitmap(mainDC, w, h);
	m_hGrayDC = ::CreateCompatibleDC(mainDC);
	::SelectObject(m_hGrayDC, m_hGrayBit);

	// 원본의 픽셀을 하나씩 읽어서 흑백으로 바꿔 옮긴다
	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			COLORREF color = ::GetPixel(m_hDC, x, y);

			// 분홍색(255, 0, 255)은 투명색이라 그대로 둬야 그릴 때 빠진다
			if (color != RGB(255, 0, 255))
			{
				// 빨강, 초록, 파랑의 평균을 세 색에 똑같이 넣으면 회색이 된다
				int gray = (GetRValue(color) + GetGValue(color) + GetBValue(color)) / 3;
				color = RGB(gray, gray, gray);
			}

			::SetPixel(m_hGrayDC, x, y, color);
		}
	}
}

Texture::~Texture()
{
	if (m_hGrayDC != nullptr)
	{
		::DeleteDC(m_hGrayDC);
		::DeleteObject(m_hGrayBit);
	}
	::DeleteDC(m_hFlipDC);       // 거울 판도 붓 → 종이 순서로
	::DeleteObject(m_hFlipBit);
	if (m_hMaskBit != nullptr)
		DeleteObject(m_hMaskBit);
	::DeleteDC(m_hDC);
	::DeleteObject(m_hBit);
}
