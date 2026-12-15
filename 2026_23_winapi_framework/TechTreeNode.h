#pragma once
#include "Object.h"
#include "CurrencyManager.h"

class Texture;
class Renderer;
class TextComponent;
class LineObject;

// 노드가 화면에 어떻게 보이는지
enum class NodeState
{
	Hidden,	// 앞 노드가 아직 안 보이는 상태라 아예 안 보인다
	Hint,	// 앞 노드는 열렸지만 아직 업그레이드 전이다. 내용 없이 회색 틀만 보여서 노드가 있다는 것만 알려 준다
	Open,	// 앞 노드를 다 업그레이드해서 내용이 보이고 살 수 있다
};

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
	// 앞 노드 상태를 보고 숨김 / 회색 틀 / 열림을 정하고, 들어오는 선도 같이 맞춘다
	void RefreshVisible();
	NodeState GetState() const { return m_state; }
public:
	void ClickBtn();
private:
	// 아직 업그레이드 안 한 노드 아래에 필요한 재화와 개수를 쓴다
	void RenderCost(HDC hdc);
	NodeState CalcState();
private:
	Texture* m_frameTexture = nullptr;
	TextComponent* m_textRenderer;
private:
	wstring m_key;
	wstring m_name;
	NodeState m_state = NodeState::Open;
	bool m_isUpgrade = false;
	vector<TechTreeNode*> m_prevNodes;
	vector<TechTreeNode*> m_nextNodes;
	vector<LineObject*> m_inLines;	// m_prevNodes와 같은 순서. i번째 선은 i번째 앞 노드에서 들어온다 (선이 없으면 nullptr)
	long long m_costs[static_cast<int>(CurrencyType::END)] = {};
	Event m_evt;
	Texture* m_texture = nullptr;	// 노드 가운데에 그리는 아이콘. 없으면 이름만 가운데에 쓴다
private:
	// 업그레이드한 노드의 key. 씬이 바뀌어도 남는다
	static std::unordered_set<wstring> s_upgradedKeys;
};
