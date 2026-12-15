#pragma once

class TechTreeNode;
class LineObject;

class Scene;
class Object;

class NodeInits
{
public:
	// 만든 노드 목록을 돌려준다 (메뉴에서 노드 위를 눌렀는지 볼 때 쓴다)
	static vector<TechTreeNode*> InitTechTreeNodes(Scene* scene);
private:
	static TechTreeNode* CreateNode(Scene* scene, const wstring& key, Vector2 pos, wstring data, long long goldCost, std::function<void()> upgradeEvt);
	// prev가 업그레이드돼야 next가 보이도록 잇고, 둘 사이에 선을 긋는다
	static void Connect(Scene* scene, TechTreeNode* prev, TechTreeNode* next);
	static LineObject* CreateLine(Scene* scene, Object* start, Object* end);
};
