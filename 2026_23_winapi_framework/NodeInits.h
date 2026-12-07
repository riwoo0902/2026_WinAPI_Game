#pragma once

class TechTreeScene;
class TechTreeNode;
//class WeaponTreeScene;

class NodeInits
{
public:
	static void InitTechTreeNodes(TechTreeScene* scene);
	//static void InitWeaponTreeNodes(WeaponTreeScene* scene);
private:
	static TechTreeNode* CreateNode(TechTreeScene* scene);

	//static Vector2 m_nodeSize = { 150, 150 };
	//static Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
};

