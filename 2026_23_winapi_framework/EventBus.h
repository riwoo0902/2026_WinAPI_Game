#pragma once
#include<unordered_map>
#include "Action.h"

class EventBus
{
public:
	static EventHandle Subscribe(wstring group, Event callback);
	static void UnSubscribe(wstring group, EventHandle handle);
	static void Raise(wstring group);
	static void Clear(wstring group);
private:
	static std::unordered_map<wstring, Action> events;
};

