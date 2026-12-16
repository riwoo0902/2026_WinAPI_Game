#pragma once
#include "Object.h"

class Texture;
// 번개 무기의 낙뢰 한 번
// 먹구름이 생긴다 → 번개가 친다(이때 데미지) → 먹구름이 사라진다 순서로 진행하고 스스로 사라진다
// 이 오브젝트의 위치가 번개가 땅에 닿는 점이다
class ThunderStrike :
    public Object
{
public:
    ThunderStrike();
public:
    void Update() override;
    void Render(HDC hdc) override;
private:
    void Strike();
    void DrawFrame(HDC hdc, Texture* tex, int frame, int frameWidth, int frameHeight, Vec2 center);
private:
    Texture* m_cloudTex = nullptr;    // 먹구름 시트
    Texture* m_impactTex = nullptr;   // 바닥 섬광 시트
    float m_timer = 0.f;              // 낙뢰가 시작된 뒤로 흐른 시간
    int m_step = 0;                   // 지금 몇 번째 단계인지
    bool m_isStruck = false;          // 번개가 이미 쳤는지
};
