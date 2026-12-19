#include "pch.h"
#include "Slow.h"
#include "Object.h"

void Slow::Apply(Object* target, float rate, float duration)
{
	if (target == nullptr || target->IsDead())
		return;

	Slow* slow = target->GetComponent<Slow>();
	if (slow == nullptr)
		slow = target->AddComponent<Slow>();

	// 더 센 감속이 우선
	if (slow->m_remain <= 0.f || rate >= slow->m_rate)
		slow->m_rate = std::clamp(rate, 0.f, 1.f);
	slow->m_remain = std::max(slow->m_remain, duration);
} 

void Slow::Update()
{
	if (m_remain <= 0.f)
		return;
	m_remain = std::max(0.f, m_remain - fDT);
}
