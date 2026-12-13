#include "pch.h"
#include "NodeInits.h"
#include "TechTreeScene.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"

void NodeInits::InitTechTreeNodes(TechTreeScene* scene)
{
	Vector2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	TechTreeNode* node = CreateNode(scene, 
		center, L"시작", []()
		{

		});

	node->SetCost(CurrencyType::Gold, 10);


	TechTreeNode* node2 = CreateNode(scene,
		center + Vector2{ 200, 0 }, L"공격력 증가", []()
		{
		
		});

	TechTreeNode* node3 = CreateNode(scene,
		center + Vector2{ 0, 200 }, L"범위 증가", []()
		{

		});

	TechTreeNode* node4 = CreateNode(scene,
		center + Vector2{ 400, 0 }, L"뭐하지", []()
		{

		});

	TechTreeNode* node5 = CreateNode(scene,
		center + Vector2{ 600, 0 }, L"테스트 5", []()
		{
			
		});

	CreateLine(scene, node, node2);
	CreateLine(scene, node, node3);
	CreateLine(scene, node2, node4);
	CreateLine(scene, node4, node5);
}

TechTreeNode* NodeInits::CreateNode(TechTreeScene* scene, Vector2 pos, wstring data, std::function<void()> upgradeEvt)
{
	TechTreeNode* node = scene->AddObject<TechTreeNode>(Layer::Default);

	node->SetPos(pos);
	node->SetData(data);
	node->SetUpgradeEvt(upgradeEvt);

	return node;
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
