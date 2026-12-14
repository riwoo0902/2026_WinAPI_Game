#pragma once
#include "Object.h"

class Texture;
// 금화가 위로 튀어 올랐다가 사라지는 이펙트
class CoinPop :
    public Object
{
public:
    CoinPop();
    void Update() override;
    void Render(HDC hdc) override;
private:
    Texture* m_tex = nullptr;
    float m_timer = 0.f;
    float m_speed = 0.f;
};
