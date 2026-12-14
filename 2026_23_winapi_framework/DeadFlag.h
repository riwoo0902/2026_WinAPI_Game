#pragma once
#include "Component.h"

class DeadFlag : public Component
{
public:
	DeadFlag();
	virtual ~DeadFlag();
public:
	void Update() override;
public:
	void SetLifeTime(float lifrTime);
private:
	float m_initTime;
	float m_lifeTime;
};

