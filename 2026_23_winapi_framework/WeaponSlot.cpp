#include "pch.h"
#include "WeaponSlot.h"
#include "Button.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "WeaponManager.h"

// 칸은 스킬 트리의 칸 그림을 같이 쓴다
const wchar_t* const SLOT_USABLE_KEY = L"SlotBuyable";   // 쓸 수 있는 무기
const wchar_t* const SLOT_LOCKED_KEY = L"SlotLocked";    // 아직 해금하지 않은 무기

// 칸 그림은 20픽셀, 무기 그림은 16픽셀이라서 무기 그림은 칸 크기의 0.8배로 그린다
const float ICON_RATE = 0.8f;

// 장착 중인 무기는 칸 둘레에 노란 테두리를 두른다
const int EQUIP_PEN_WIDTH = 2;                           // 테두리 두께
const COLORREF EQUIP_LINE_COLOR = RGB(255, 214, 90);
const float EQUIP_BORDER_GAP = 3.f;                      // 칸에서 이만큼 바깥에 두른다

WeaponSlot::WeaponSlot()
{
	m_equipPen = ::CreatePen(PS_SOLID, EQUIP_PEN_WIDTH, EQUIP_LINE_COLOR);

	Button* btn = AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { OnClick(); });
}

WeaponSlot::~WeaponSlot()
{
	::DeleteObject(m_equipPen);
}

void WeaponSlot::SetWeapon(WeaponType type, Texture* icon)
{
	m_type = type;
	m_icon = icon;

	// 잠긴 무기를 그릴 때 쓸 흑백 그림을 미리 만들어 둔다 (같은 그림은 한 번만 만들어진다)
	if (m_icon != nullptr)
		m_icon->MakeGray();
}

void WeaponSlot::Render(HDC hdc)
{
	WeaponManager* wm = GET_SINGLE(WeaponManager);
	bool canUse = wm->CanUse(m_type);
	bool equipped = canUse && wm->GetCurWeaponType() == m_type;

	// 1. 칸. 쓸 수 있으면 흰 칸, 잠겨 있으면 회색 칸
	const wchar_t* slotKey = canUse ? SLOT_USABLE_KEY : SLOT_LOCKED_KEY;
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(slotKey), GetPos(), GetSize());

	// 2. 무기 그림. 잠겨 있으면 흑백 복사본으로 그린다
	if (m_icon != nullptr)
	{
		HDC texDC = canUse ? m_icon->GetTextureDC() : m_icon->GetGrayDC();

		// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
		RECT rt = Utils::MakeRect(GetPos(), GetSize() * ICON_RATE);
		::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
			texDC, 0, 0, m_icon->GetWidth(), m_icon->GetHeight(), RGB(255, 0, 255));
	}

	// 3. 장착 중이면 칸 둘레에 테두리를 두른다
	if (equipped)
	{
		// 안을 칠하지 않고 선만 그리려고 속이 빈 브러시(NULL_BRUSH)를 고른다
		HPEN oldPen = (HPEN)::SelectObject(hdc, m_equipPen);
		HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(NULL_BRUSH));

		Vec2 gap = { EQUIP_BORDER_GAP * 2.f, EQUIP_BORDER_GAP * 2.f };
		Utils::DrawRect(hdc, GetPos(), GetSize() + gap);

		// 다른 오브젝트가 영향을 받지 않게 원래 펜과 브러시로 되돌린다
		::SelectObject(hdc, oldPen);
		::SelectObject(hdc, oldBrush);
	}
}

void WeaponSlot::OnClick()
{
	// 장착 중인 무기를 다시 누르면 기본 무기로 돌아간다
	WeaponManager* wm = GET_SINGLE(WeaponManager);
	if (!wm->CanUse(m_type))
		return;

	wm->SetWeapon(wm->GetCurWeaponType() == m_type ? WeaponType::Default : m_type);
}
