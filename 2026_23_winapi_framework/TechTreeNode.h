#pragma once
#include "Object.h"
#include "CurrencyManager.h"

class Texture;
class Renderer;
class TextComponent;

class TechTreeNode : public Object
{
	using Event = std::function<void()>;
public:
	TechTreeNode();
public:
	void Init();
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetUpgradeEvt(Event evt);
	void SetData(wstring name);
	void SetTexture(Texture* texture);
	void SetPrevNodes(vector<TechTreeNode*> prevNodes);
	void SetCost(CurrencyType type, long long cost);
public:
	void Upgrade();
	bool PrevComplete();
	bool CanUpgrade();
	bool IsUpgrade();
public:
	void ClickBtn();
private:
	Renderer* m_frameRenderer;
	Renderer* m_iconRenderer;
	TextComponent* m_textRenderer;
private:
	bool m_isUpgrade;
	vector<TechTreeNode*> m_prevNodes;
	long long m_costs[static_cast<int>(CurrencyType::END)];
	Event m_evt;
	Texture* m_texture;
};

