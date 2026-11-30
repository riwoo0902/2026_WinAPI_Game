#pragma once
#include<unordered_map>
//#include<unordered_set>

using Event = std::function<void()>;

struct Handle
{
public:
	Event evt;
	UINT id;
public:
	bool operator==(Handle other) 
	{ 
		return id == other.id; 
	};
};

class EventBus
{
	DECLARE_SINGLE(EventBus);
public:
	Handle Subscribe(wstring group, Event callback);
	void UnSubscribe(wstring group, Handle handle);
	void Raise(wstring group);
	void Clear(wstring group);
	void ClearAll();
private:
	UINT GetuniqueId() { return id++; };
private:
	std::unordered_map<wstring, vector<Handle>> events;
	UINT id = 0;
};

