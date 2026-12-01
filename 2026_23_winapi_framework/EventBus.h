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
	//cpp 에서 stataic 작성하는게 귀찮으니 함수로 만들기
	static std::unordered_map<wstring, Action>& Events()
	{
		static std::unordered_map<wstring, Action> events;
		return events;
	}
};

