#include "pch.h"
#include "WeaponSlot.h"
#include "Button.h"
#include "Texture.h"
#include "WeaponManager.h"

const int NORMAL_PEN_WIDTH = 4;          // 평소 테두리 두께
const int EQUIP_PEN_WIDTH = 7;           // 장착 중일 때 테두리 두께
const COLORREF NORMAL_LINE_COLOR = RGB(16, 20, 40);
const COLORREF EQUIP_LINE_COLOR = RGB(242, 180, 65);
const COLORREF NORMAL_FILL_COLOR = RGB(255, 255, 255);
const COLORREF EQUIP_FILL_COLOR = RGB(255, 244, 207);
const COLORREF LOCK_LINE_COLOR = RGB(60, 62, 72);      // 쓸 수 없을 때 테두리
const COLORREF LOCK_FILL_COLOR = RGB(110, 112, 122);    // 쓸 수 없을 때 바탕
const BYTE LOCK_ICON_ALPHA = 90;                         // 쓸 수 없을 때 무기 그림 진하기 (255가 원래 진하기)
const float ICON_SIZE = 64.f;            // 무기 그림이 들어갈 칸의 크기 (비율은 유지한다)

WeaponSlot::WeaponSlot()
{
	m_normalPen = ::CreatePen(PS_SOLID, NORMAL_PEN_WIDTH, NORMAL_LINE_COLOR);
	m_equipPen = ::CreatePen(PS_SOLID, EQUIP_PEN_WIDTH, EQUIP_LINE_COLOR);
	m_normalBrush = ::CreateSolidBrush(NORMAL_FILL_COLOR);
	m_equipBrush = ::CreateSolidBrush(EQUIP_FILL_COLOR);
	m_lockPen = ::CreatePen(PS_SOLID, NORMAL_PEN_WIDTH, LOCK_LINE_COLOR);
	m_lockBrush = ::CreateSolidBrush(LOCK_FILL_COLOR);

	Button* btn = AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { OnClick(); });
}

WeaponSlot::~WeaponSlot()
{
	::DeleteObject(m_normalPen);
	::DeleteObject(m_equipPen);
	::DeleteObject(m_normalBrush);
	::DeleteObject(m_equipBrush);
	::DeleteObject(m_lockPen);
	::DeleteObject(m_lockBrush);
}

void WeaponSlot::SetWeapon(WeaponType type, Texture* icon)
{
	m_type = type;
	m_icon = icon;
}

void WeaponSlot::Render(HDC hdc)
{
	WeaponManager* wm = GET_SINGLE(WeaponManager);
	bool canUse = wm->CanUse(m_type);
	bool equipped = canUse && wm->GetCurWeaponType() == m_type;

	HPEN pen = !canUse ? m_lockPen : (equipped ? m_equipPen : m_normalPen);
	HBRUSH brush = !canUse ? m_lockBrush : (equipped ? m_equipBrush : m_normalBrush);
	HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, brush);
	Utils::DrawRect(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldPen);
	::SelectObject(hdc, oldBrush);

	if (m_icon == nullptr)
		return;

	// 무기 그림마다 가로세로 비율이 달라서, 긴 쪽을 ICON_SIZE에 맞춰 늘린다
	float scale = std::min(ICON_SIZE / m_icon->GetWidth(), ICON_SIZE / m_icon->GetHeight());
	Vec2 iconSize = Vec2((float)m_icon->GetWidth(), (float)m_icon->GetHeight()) * scale;
	if (canUse)
		Utils::DrawTexture(hdc, m_icon, GetPos(), iconSize);
	else
		Utils::DrawTextureAlpha(hdc, m_icon, GetPos(), iconSize, LOCK_ICON_ALPHA);
}

void WeaponSlot::OnClick()
{
	// 장착 중인 무기를 다시 누르면 기본 무기로 돌아간다
	WeaponManager* wm = GET_SINGLE(WeaponManager);
	if (!wm->CanUse(m_type))
		return;
	wm->SetWeapon(wm->GetCurWeaponType() == m_type ? WeaponType::Default : m_type);
}
