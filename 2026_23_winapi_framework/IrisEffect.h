#pragma once
#include "Object.h"
#include "IUIObject.h"

// 화면이 원 모양으로 닫히거나 열리는 전환 효과
// 가운데에 동그란 구멍이 뚫린 그림(iris_hole.bmp)을 그리고, 그 그림의 크기를 바꿔서 구멍을 줄이거나 키운다
class IrisEffect :
    public Object, public IUIObject
{
private:
    enum class State { None, Close, Open };
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void Close();   // 지금 화면을 원 모양으로 닫는다
    void Open();    // 까만 화면에서 시작해 원 모양으로 연다
    bool IsClosed() const;
    bool IsOpening() const { return m_state == State::Open; }
private:
    float GetRadius(float time) const;
    void SetStartRadius();
private:
    State m_state = State::None;
    float m_timer = 0.f;
    float m_startRadius = 0.f;    // 화면을 하나도 가리지 않는 반지름
    float m_radius = 0.f;
};
