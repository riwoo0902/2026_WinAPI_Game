#include "pch.h"
#include "Cloud.h"
#include "Texture.h"
#include "ResourceManager.h"

Cloud::Cloud()
{
	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Cloud");
	if (m_tex == nullptr)
		return;

	constexpr float SIZE_SCALE = 1.5f;
	SetSize(Vec2(m_tex->GetWidth(), m_tex->GetHeight()) * SIZE_SCALE);
}

void Cloud::Update()
{
	Translate({ m_speed * fDT, 0.f });

	// 화면 오른쪽으로 다 나가면 왼쪽 밖에서 다시 시작
	float halfWidth = GetSize().x / 2.f;
	if (GetPos().x - halfWidth > WINDOW_WIDTH)
		SetPos(Vec2(-halfWidth, (float)(rand() % WINDOW_HEIGHT)));
}

void Cloud::Render(HDC hdc)
{
	constexpr BYTE CLOUD_ALPHA = 72;
	Utils::DrawTextureAlpha(hdc, m_tex, GetPos(), GetSize(), CLOUD_ALPHA);
}
