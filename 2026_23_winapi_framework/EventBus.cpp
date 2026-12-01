#include "pch.h"
#include "EventBus.h"

EventHandle EventBus::Subscribe(wstring group, Event callback)
{
	EventHandle handle = Events()[group].Subscribe(callback);
	return handle;
}

void EventBus::UnSubscribe(wstring group, EventHandle handle)
{
	Events()[group].UnSubscribe(handle);
}

void EventBus::Raise(wstring group)
{
	Events()[group].Raise();
}

void EventBus::Clear(wstring group)
{
	Events()[group].Clear();
}
