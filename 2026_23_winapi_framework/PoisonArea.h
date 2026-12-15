#pragma once
#include "Object.h"

class Texture;

// 바닥에 깔리는 독가스 장판
// 위에 있는 적에게 일정 간격으로 데미지, 업그레이드 시 이동속도도 줄임
class PoisonArea : public Object
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Init(float radius, float duration);
private:
	Texture* m_texture = nullptr;
	float m_radius = 0.f;
	float m_remain = 0.f;
	float m_tickTimer = 0.f;
};
