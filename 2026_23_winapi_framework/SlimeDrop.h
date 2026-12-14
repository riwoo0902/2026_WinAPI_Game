#pragma once
#include "Object.h"

class Animator;
class Texture;
// 하늘에서 떨어지는 슬라임 (타이틀 화면 연출용)
// 떨어지는 동안에는 공격 대상이 아니고, 땅에 닿으면 사라지면서 그 자리에 진짜 슬라임을 만든다
class SlimeDrop :
    public Object
{
public:
    SlimeDrop();
    ~SlimeDrop() override;
    void Update() override;
    void Render(HDC hdc) override;
public:
    void Drop(Vec2 landPos, float startY);
    static int GetCount() { return s_count; }
private:
    void Land();
private:
    // 지금 떨어지고 있는 슬라임 수. static이라 모든 SlimeDrop이 숫자 하나를 같이 쓴다
    static int s_count;
    Animator* m_animator;
    Texture* m_shadowTex = nullptr;
    Vec2 m_landPos;          // 착지할 자리
    float m_startY = 0.f;    // 떨어지기 시작한 높이
    float m_speed = 0.f;
    int m_color = 0;
};
