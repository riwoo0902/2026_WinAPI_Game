#pragma once
#include "UIObject.h"

class Texture;

// 메뉴 아래에 놓는 무기 버튼. 누르면 그 무기를 장착하고, 장착 중인 걸 다시 누르면 해제한다
// 무기의 canUse가 false면 어둡게 그리고 눌러도 아무 일도 없다
class WeaponSlot : public UIObject
{
public:
	WeaponSlot();
	~WeaponSlot() override;
public:
	void Render(HDC hdc) override;
	void SetWeapon(WeaponType type, Texture* icon);
private:
	void OnClick();
private:
	WeaponType m_type = WeaponType::Default;
	Texture* m_icon = nullptr;

	HPEN m_normalPen;
	HPEN m_equipPen;
	HBRUSH m_normalBrush;
	HBRUSH m_equipBrush;
	HPEN m_lockPen;
	HBRUSH m_lockBrush;
};
