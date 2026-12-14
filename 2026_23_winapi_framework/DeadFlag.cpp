#include "pch.h"
#include "DeadFlag.h"
#include "Object.h"

DeadFlag::DeadFlag()
	: m_initTime(Time::GetTime())
{



}

DeadFlag::~DeadFlag()
{



}

void DeadFlag::Update()
{
	if (m_initTime + m_lifeTime <= Time::GetTime())
	{
		GetOwner()->Destroy();
	}
}

void DeadFlag::SetLifeTime(float lifrTime)
{
	m_lifeTime = lifrTime;
}
