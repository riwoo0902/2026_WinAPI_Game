#pragma once
#include "Scene.h"

class UIObject;
class TechTreeNode;

// 테크트리를 뒤에 깔아 두고, 아래쪽 버튼으로 전투 시작과 무기 장착을 하는 허브
class MenuScene : public Scene
{
public:
	void Init() override;
	void OnUpdate() override;
	void OnRelease() override;
private:
	void InitBackGround();
	void InitTechTree();
	void InitBattleBtn();
	void InitWeaponSlots();
private:
	void TechTreeDragUpdate();
	bool IsMouseOnButton();
private:
	void BattleBtn();
private:
	vector<TechTreeNode*> m_nodes;  // 노드 위에서 누른 것도 드래그로 치지 않는다 (끈 뒤 놓으면 업그레이드되는 걸 막는다)
	vector<UIObject*> m_buttons;   // 이 위에서 누른 건 드래그로 치지 않는다
	bool m_isDragging = false;
};
