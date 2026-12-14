#include "pch.h"
#include "GoldUI.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "CurrencyManager.h"

GoldUI::GoldUI()
{
	constexpr float ICON_SCALE = 2.f;

	m_iconTex = GET_SINGLE(ResourceManager)->GetTexture(L"GoldIcon");
	if (m_iconTex != nullptr)
		SetSize(Vec2(m_iconTex->GetWidth(), m_iconTex->GetHeight()) * ICON_SCALE);
}

void GoldUI::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_iconTex, GetPos(), GetSize());

	// 숫자는 아이콘 바로 오른쪽에, 세로 가운데를 맞춰서 쓴다
	constexpr float TEXT_GAP = 6.f;
	constexpr float TEXT_WIDTH = 100.f;

	long long gold = GET_SINGLE(CurrencyManager)->Get(CurrencyType::Gold);
	Vec2 textPos = GetPos() + Vec2(GetSize().x / 2.f + TEXT_GAP + TEXT_WIDTH / 2.f, 0.f);
	Utils::DrawTextBox(hdc, textPos, { TEXT_WIDTH, GetSize().y }, std::to_wstring(gold),
		RGB(255, 255, 255), DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}
