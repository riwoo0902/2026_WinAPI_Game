#pragma once
#include "Object.h"

class Texture;

// 터렛 총알, 처음 닿은 적 하나에게 피해를 주고 사라짐
class TurretBullet : public Object
{
public:
	TurretBullet();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Init(Vector2 dir, float speed, float maxDistance);
private:
	Texture* m_texture = nullptr;
	Vector2 m_dir;
	float m_speed = 0.f;
	float m_remainDistance = 0.f;	// 이만큼 날아가면 사라짐
};
