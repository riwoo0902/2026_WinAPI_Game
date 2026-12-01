#pragma once

using Event = std::function<void()>;

using EventHandle = UINT;

class Action
{
public:
	Action();
	CopySealed(Action);
public:
	EventHandle Subscribe(Event callback);
	void UnSubscribe(EventHandle handle);
	void Raise();
	void Clear();
private:
	UINT GetNewHandle() { return ++uniqueHandle; }
private:
	struct Entry
	{
		EventHandle handle;
		Event evt;
	};
	std::vector<Entry> entries;
	EventHandle uniqueHandle = 0;
};