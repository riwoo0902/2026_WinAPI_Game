#pragma once
#include "Object.h"
#include "CurrencyManager.h"

class Texture;
class Renderer;
class TextComponent;
class LineObject;

class TechTreeNode : public Object
{
	using Event = std::function<void()>;
public:
	TechTreeNode();
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	// 씬을 다시 만들어도 업그레이드 여부를 찾을 수 있게 노드마다 다른 이름을 준다
	void SetKey(const wstring& key);
	void SetUpgradeEvt(Event evt);
	void SetData(wstring name);
	void SetTexture(Texture* texture);
	// prev가 업그레이드돼야 이 노드가 보인다. line은 prev에서 이 노드로 이어지는 선
	void AddPrevNode(TechTreeNode* prev, LineObject* line);
	void SetCost(CurrencyType type, long long cost);
public:
	void Upgrade();
	bool PrevComplete();
	bool CanUpgrade();
	bool IsUpgrade();
	// 이전 노드가 다 업그레이드됐을 때만 노드와 들어오는 선을 보이게 한다
	void RefreshVisible();
public:
	void ClickBtn();
private:
	Renderer* m_frameRenderer;
	Renderer* m_iconRenderer = nullptr;
	TextComponent* m_textRenderer;
private:
	wstring m_key;
	bool m_isUpgrade = false;
	vector<TechTreeNode*> m_prevNodes;
	vector<TechTreeNode*> m_nextNodes;
	vector<LineObject*> m_inLines;
	long long m_costs[static_cast<int>(CurrencyType::END)] = {};
	Event m_evt;
	Texture* m_texture = nullptr;
private:
	// 업그레이드한 노드의 key. 씬이 바뀌어도 남는다
	static std::unordered_set<wstring> s_upgradedKeys;
};
