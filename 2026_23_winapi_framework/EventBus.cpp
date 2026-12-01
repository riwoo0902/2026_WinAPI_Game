#include "pch.h"
#include "EventBus.h"

std::unordered_map<wstring, Action> EventBus::events;

EventHandle EventBus::Subscribe(wstring group, Event callback)
{
	EventHandle handle = events[group].Subscribe(callback);
	return handle;
}

void EventBus::UnSubscribe(wstring group, EventHandle handle)
{
	events[group].UnSubscribe(handle);
}

void EventBus::Raise(wstring group)
{
	events[group].Raise();
}

void EventBus::Clear(wstring group)
{
	events[group].Clear();
}
