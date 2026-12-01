#include "pch.h"
#include "Bullet.h"
#include "CircleCollider.h"

Bullet::Bullet()
{
	AddComponent<CircleCollider>();
	EventBus::Raise(L"Player Print");
}

void Bullet::Update()
{
	Translate(m_velocity * fDT);
	if (IsOutOfBounds())
		SetActive(false);
}

void Bullet::Render(HDC hdc)
{
	HBRUSH brush = ::CreateSolidBrush(RGB(255, 0, 0));
	HBRUSH oldbrush = (HBRUSH)::SelectObject(hdc, brush);
	Utils::DrawEllipse(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldbrush);
	::DeleteObject(brush);
}

bool Bullet::IsOutOfBounds() const
{
	Vec2 pos = GetPos();
	Vec2 half = GetSize() / 2.f;
	return pos.x + half.x < 0.f || pos.x - half.x > WINDOW_WIDTH
		|| pos.y + half.y < 0.f || pos.y - half.y > WINDOW_HEIGHT;
}
