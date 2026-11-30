#include "pch.h"
#include "EventBus.h"


Handle EventBus::Subscribe(wstring group, Event callback)
{
	UINT id = GetuniqueId();
	Handle handle = { callback , id };
	events[group].push_back(handle);
	return handle;
}

void EventBus::UnSubscribe(wstring group, Handle handle)
{
	std::remove(events[group].begin(), events[group].end(), handle);
}

void EventBus::Raise(std::wstring group)
{
	for (auto handle : events[group])
	{
		handle.evt();
	}
}

void EventBus::Clear(wstring group)
{
	events[group].clear();
}

void EventBus::ClearAll()
{
	events.clear();
}
