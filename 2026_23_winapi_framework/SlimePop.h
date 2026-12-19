#pragma once
#include "Object.h"

class Animator;
// 슬라임이 죽은 자리에서 하얀 슬라임이 잠깐 커졌다가 터지는 효과
// 다 커지면 파티클(HitParticle)을 만들고 스스로 사라진다
class SlimePop :
    public Object
{
public:
    SlimePop();
    void Update() override;
public:
    void Play(int color, bool flipX);
private:
    Animator* m_animator;
    Vec2 m_startPos;    // 처음 자리 (발밑을 고정하려고 기억해 둔다)
    Vec2 m_baseSize;    // 커지기 전 크기
    int m_color = 0;    // 터질 때 파티클 색
    float m_timer = 0.f;
};
