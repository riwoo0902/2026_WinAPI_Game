#pragma once
#include "Scene.h"

class Button;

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
	void InitBottomBar();
	void InitBattleBtn();
	void InitWeaponSlots();
private:
	void TechTreeDragUpdate();
	bool IsMouseOnButton();
private:
	void BattleBtn();
private:
	// 시작·무기 버튼과 테크트리 노드의 버튼. 이 위에서 누른 건 드래그로 치지 않는다
	// (노드를 끈 뒤 놓으면 업그레이드되는 것도 이걸로 막는다)
	vector<Button*> m_buttons;
	bool m_isDragging = false;
	// 카메라가 갈 수 있는 범위. 노드가 놓인 곳을 다 볼 수 있게 InitTechTree에서 정한다
	Vector2 m_camMin;
	Vector2 m_camMax;
};
