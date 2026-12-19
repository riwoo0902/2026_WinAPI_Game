#pragma once
#include "Object.h"
#include "IUIObject.h"

class TechTreeNode;

// 스킬 트리에서 마우스를 올린 칸의 이름과 가격을 보여 주는 설명창
// 칸 위쪽에서 아래부터 위로 펼쳐지고, 마우스가 칸에서 나가면 다시 접힌다
class TreeTooltip :
    public Object, public IUIObject
{
public:
    TreeTooltip();
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetNodes(const vector<TechTreeNode*>& nodes);
private:
    TechTreeNode* FindHoverNode();
    void RenderPanel(HDC hdc, int left, int bottom, int height);
    void RenderInfo(HDC hdc, int left, int bottom);
    void RenderCost(HDC hdc, float centerX, float y);
private:
    vector<TechTreeNode*> m_nodes;      // 마우스가 올라갔는지 살펴볼 칸들
    TechTreeNode* m_target = nullptr;   // 지금 설명창이 붙어 있는 칸 (없으면 안 그린다)
    float m_height = 0.f;               // 지금 보이는 높이 (확대하기 전 픽셀)
    float m_timer = 0.f;                // 펼치기 또는 접기를 시작한 뒤 흐른 시간
    bool m_isClosing = false;           // 접히는 중인지
    float m_closeStartHeight = 0.f;     // 접히기 시작한 순간의 높이
};
