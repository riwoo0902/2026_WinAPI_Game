#pragma once
#include "Object.h"

class Texture;
// 독가스와 독 장판의 그림만 맡는 이펙트 (데미지 판정은 PoisonArea가 한다)
// 생길 때 커지면서 진해지고, 지속 시간 동안 16장을 반복 재생하다가, 끝나면 옅어지며 사라진다
class GasEffect :
    public Object
{
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void Play(float radius, float duration, bool isPool);
private:
    float GetScaleRate() const;
    BYTE GetAlpha() const;
private:
    Texture* m_texture = nullptr;
    int m_frameSize = 0;        // 시트 한 칸의 크기 (가로와 세로가 같다)
    float m_drawSize = 0.f;     // 다 커졌을 때 화면에 그리는 한 변의 길이
    float m_appearTime = 0.f;   // 생기는 데 걸리는 시간
    float m_duration = 0.f;     // 지속 시간 (이 시간이 지나면 옅어지기 시작한다)
    float m_timer = 0.f;        // 만들어진 뒤로 흐른 시간
    int m_startFrame = 0;       // 몇 번째 칸부터 재생할지
};
