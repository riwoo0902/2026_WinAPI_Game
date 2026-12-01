#include "pch.h"
#include "Action.h"

Action::Action()
{

}

EventHandle Action::Subscribe(Event callback)
{
	if (!callback) return 0;
	EventHandle newId = GetNewHandle();
	entries.push_back({ newId, std::move(callback) });
	return newId;
}

void Action::UnSubscribe(EventHandle handle)
{
	std::erase_if(entries, [&](const Entry& e) { return e.handle == handle; });
}

void Action::Raise()
{
	auto snapshot = entries;
	for (const Entry& e : snapshot)
	{
		if (e.evt) 
			e.evt();
	}
}

void Action::Clear()
{
	entries.clear();
}