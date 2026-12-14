#include "pch.h"
#include "NodeInits.h"
#include "Scene.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"

vector<TechTreeNode*> NodeInits::InitTechTreeNodes(Scene* scene)
{
	Vector2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	// key는 업그레이드 기록에 쓰이니 한 번 정하면 바꾸지 않는다
	TechTreeNode* node = CreateNode(scene, L"Start",
		center, L"시작", []()
		{

		});

	node->SetCost(CurrencyType::Gold, 10);


	TechTreeNode* node2 = CreateNode(scene, L"AttackUp",
		center + Vector2{ 200, 0 }, L"공격력 증가", []()
		{


		});

	TechTreeNode* node3 = CreateNode(scene, L"RangeUp",
		center + Vector2{ 0, 200 }, L"범위 증가", []()
		{


		});

	TechTreeNode* node4 = CreateNode(scene, L"Test4",
		center + Vector2{ 400, 0 }, L"뭐하지", []()
		{


		});

	TechTreeNode* node5 = CreateNode(scene, L"Test5",
		center + Vector2{ 600, 0 }, L"테스트 5", []()
		{


		});

	Connect(scene, node, node2);
	Connect(scene, node, node3);
	Connect(scene, node2, node4);
	Connect(scene, node4, node5);

	vector<TechTreeNode*> nodes = { node, node2, node3, node4, node5 };

	// 이전 노드를 다 업그레이드한 노드만 보이게 한다
	for (TechTreeNode* n : nodes)
		n->RefreshVisible();

	return nodes;
}

TechTreeNode* NodeInits::CreateNode(Scene* scene, const wstring& key, Vector2 pos, wstring data, std::function<void()> upgradeEvt)
{
	TechTreeNode* node = scene->AddObject<TechTreeNode>(Layer::Default);

	node->SetPos(pos);
	node->SetKey(key);
	node->SetData(data);
	node->SetUpgradeEvt(upgradeEvt);

	return node;
}

void NodeInits::Connect(Scene* scene, TechTreeNode* prev, TechTreeNode* next)
{
	LineObject* line = CreateLine(scene, prev, next);
	next->AddPrevNode(prev, line);
}

LineObject* NodeInits::CreateLine(Scene* scene, Object* start, Object* end)
{
	LineObject* line = scene->AddObject<LineObject>(Layer::Default);
	line->SetZOrder(-1);
	line->SetLine(start->GetPos(), end->GetPos());
	HPEN pen = GET_SINGLE(ResourceManager)->GetPen(PenType::TreeLine);
	line->SetPen(pen);
	return line;
}
