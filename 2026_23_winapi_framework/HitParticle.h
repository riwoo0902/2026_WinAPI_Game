#pragma once
#include "Object.h"

class Animator;
// 맞은 자리에서 조각들이 터져 나가는 그림을 한 번 재생하고 사라지는 이펙트
class HitParticle :
    public Object
{
public:
    HitParticle();
public:
    void Play(int color, float scale);
private:
    Animator* m_animator;
};
