#pragma once
#include "Scene.h"

struct TechNodeView
{
	Vector2 pos;
	wstring name;
	bool unlocked;
};

class TechTreeScene : public Scene
{
public:
	void Init() override;
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void InitBackGround();
	void InitExitBtn();
	void InitNodes();
	void InitGDI();
private:
	void TechTreeDragUpdate();
private:
	void DrawBackground(HDC hdc);
	void DrawLinks(HDC hdc);
	void DrawNodes(HDC hdc);
private:
	void TechTreeExit();
private:
	Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	Vector2 m_nodeSize = { 220, 90 };

	vector<TechNodeView> m_nodes;
	vector<std::pair<int, int>> m_links;

	HBRUSH m_bgBrush = nullptr;
	HBRUSH m_unlockBrush = nullptr;
	HBRUSH m_lockBrush = nullptr;
	HPEN m_nodePen = nullptr;
	HPEN m_activeLinkPen = nullptr;
	HPEN m_lockLinkPen = nullptr;

	Vector2 cameraPos;
	float DrawSpeed = 300;
	const Vector2 CameraWorldSize = { 2000, 1500 };
};