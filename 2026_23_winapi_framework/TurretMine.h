#pragma once
#include "Object.h"

class Texture;

// 터렛이 까는 지뢰, 적이 밟으면 터지면서 주변에 피해
class TurretMine : public Object
{
public:
	TurretMine();
	void Update() override;
	void Render(HDC hdc) override;
private:
	void Explode();
private:
	Texture* m_texture = nullptr;
};
