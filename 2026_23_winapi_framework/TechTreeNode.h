#pragma once
#include "Object.h"
#include "CurrencyManager.h"

class TechTreeNode : public Object
{
public:
	TechTreeNode();
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetData(wstring name);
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
	bool m_isUpgrade;
	wstring m_name;
	vector<TechTreeNode*> m_prevNodes;
	long long m_costs[static_cast<int>(CurrencyType::END)];
};

