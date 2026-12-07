#include "pch.h"
#include "NodeInits.h"
#include "TechTreeScene.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"

void NodeInits::InitTechTreeNodes(TechTreeScene* scene)
{
	TechTreeNode* node = CreateNode(scene);

}

TechTreeNode* NodeInits::CreateNode(TechTreeScene* scene)
{
	TechTreeNode* node = scene->AddObject<TechTreeNode>(Layer::Default);
	Button* btn = node->AddComponent<Button>();
	btn->OnEvent.Subscribe([node]() { node->ClickBtn();});
	Renderer* renderer = node->AddComponent<Renderer>();
	Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"TreeNodeFrame");
	renderer->SetTexture(texture);
	return node;
}
