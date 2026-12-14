#pragma once
#include "Component.h"

// 이동속도 감소 상태, 움직이는 적이 GetSpeedRate() 를 곱해서 사용
class Slow : public Component
{
public:
	void Update() override;
public:
	// 적에게 감속을 건다 (없으면 붙임)
	static void Apply(Object* target, float rate, float duration);
	float GetSpeedRate() const { return m_remain > 0.f ? 1.f - m_rate : 1.f; }
private:
	float m_rate = 0.f;		// 0.5 = 50% 감소
	float m_remain = 0.f;
};
