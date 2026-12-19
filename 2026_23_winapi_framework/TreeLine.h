#pragma once
#include "LineObject.h"

class TechTreeNode;
// 스킬 트리의 칸과 칸을 잇는 선. 가로와 세로로만 꺾인다
// 기존 LineObject를 물려받아서 그리는 부분(Render)만 바꿨다
// 그래서 TechTreeNode가 선을 숨기거나 보이게 하는 기존 코드는 그대로 쓸 수 있다
class TreeLine :
    public LineObject
{
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetNodes(TechTreeNode* prev, TechTreeNode* next);
private:
    bool IsBought();
    void DrawPath(HDC hdc, HBRUSH brush, Vec2 points[], float startLen, float endLen);
    Vec2 GetPathPoint(Vec2 points[], float len);
    void DrawSegment(HDC hdc, HBRUSH brush, Vec2 from, Vec2 to);
private:
    TechTreeNode* m_prev = nullptr;   // 선이 나가는 칸
    TechTreeNode* m_next = nullptr;   // 선이 들어가는 칸
};
