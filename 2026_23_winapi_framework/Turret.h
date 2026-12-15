#pragma once
#include "Object.h"

class Texture;
class TurretWeapon;

// 설치된 터렛, 값은 TurretWeapon 에서 바로 읽어서 업그레이드가 즉시 반영됨
class Turret : public Object
{
public:
	Turret();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Init(float duration);
private:
	bool LayMine(TurretWeapon* weapon);
	bool Shoot(TurretWeapon* weapon);
private:
	Texture* m_texture = nullptr;
	float m_remain = 0.f;
	float m_attackTimer = 0.f;
};
