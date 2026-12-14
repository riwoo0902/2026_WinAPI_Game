#pragma once
#include "AttackRange.h"

// 마우스 대신 스스로 슬라임을 찾아가서 공격하는 범위 원 (타이틀 화면 연출용)
// 그림과 크기 계산은 AttackRange 것을 그대로 물려받아 쓴다
class AutoAttackRange :
    public AttackRange
{
private:
    enum class State { Find, Move, Aim, Rest };
public:
    void Update() override;
private:
    void FindUpdate();
    void MoveUpdate();
    void AimUpdate();
    void RestUpdate();
private:
    Object* FindNearest();
    bool IsAlive(Object* target);
private:
    State m_state = State::Find;
    Object* m_target = nullptr;   // 지금 쫓아가는 슬라임
    float m_timer = 0.f;
};
