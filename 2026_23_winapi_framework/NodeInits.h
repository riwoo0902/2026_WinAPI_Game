#pragma once

class TechTreeScene;
class TechTreeNode;
class LineObject;

class Scene;
class Object;
//class WeaponTreeScene;

class NodeInits
{
public:
	static void InitTechTreeNodes(TechTreeScene* scene);

	//static void InitWeaponTreeNodes(WeaponTreeScene* scene);
private:
	static TechTreeNode* CreateNode(TechTreeScene* scene, Vector2 pos, wstring data, std::function<void()> upgradeEvt);
	static LineObject* CreateLine(Scene* scene, Object* start, Object* end);
	//static Vector2 m_nodeSize = { 150, 150 };
	//static Vector2 WINDOW_CENTER = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
};

