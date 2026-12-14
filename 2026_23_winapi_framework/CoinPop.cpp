#include "pch.h"
#include "CoinPop.h"
#include "Texture.h"
#include "ResourceManager.h"

// 사라질 때까지 걸리는 시간
const float LIFE_TIME = 0.5f;
// 처음 튀어 오르는 속도 (사라질 때쯤 0이 되도록 점점 줄어든다)
const float POP_SPEED = 120.f;
const float SIZE_SCALE = 2.f;

CoinPop::CoinPop()
{
	m_speed = POP_SPEED;

	m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"GoldIcon");
	if (m_tex != nullptr)
		SetSize(Vec2(m_tex->GetWidth(), m_tex->GetHeight()) * SIZE_SCALE);
}

void CoinPop::Update()
{
	m_timer += fDT;
	if (m_timer >= LIFE_TIME)
	{
		Destroy();
		return;
	}

	// 화면은 위쪽이 y가 작아서, 위로 가려면 y를 줄인다
	Translate({ 0.f, -m_speed * fDT });
	m_speed -= POP_SPEED / LIFE_TIME * fDT;
}

void CoinPop::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());
}
