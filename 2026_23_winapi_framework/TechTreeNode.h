#pragma once
#include "Object.h"

class TechTreeNode : public Object
{
public:
	TechTreeNode();
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetData(wstring name);
public:
	void Upgrade();
	bool CanUpgrade();
	bool IsUpgrade();
public:
	void ClickBtn();
private:
	bool m_isUpgrade;
	wstring m_name;
};

