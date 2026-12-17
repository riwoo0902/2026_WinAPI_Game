#pragma once
#include "Object.h"

// 꺾인 선을 이루는 점의 개수 (양 끝 점 포함)
const int BOLT_POINT_COUNT = 7;

// 두 점 사이에 긋는 꺾인 번개 선
// 굵은 선 → 조금 가는 선 → 가는 파란 선 순서로 바뀐 뒤 스스로 사라진다
// 낙뢰의 번개 줄기와, 적에서 적으로 튕기는 연쇄 번개에 같이 쓴다
class LightningBolt :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetLine(Vec2 start, Vec2 end);
private:
    Vec2 m_points[BOLT_POINT_COUNT];   // 꺾인 선이 지나가는 점들
    float m_timer = 0.f;               // 만들어진 뒤로 흐른 시간
};
