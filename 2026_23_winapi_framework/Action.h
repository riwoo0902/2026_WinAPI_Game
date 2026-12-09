#pragma once

using EventHandle = UINT;

template<class T>
class Action
{
	using Event = std::function<void(T evt)>;
public:
	Action();
	CopySealed(Action);
public:
	EventHandle Subscribe(Event callback);
	void UnSubscribe(EventHandle handle);
	void Raise(T evt);
	void Clear();
private:
	UINT GetNewHandle() { return ++uniqueHandle; }
private:
	//function은 비교가 불가능 함으로 EventHandle 이랑 묶어서 관리한다.
	struct Entry
	{
		EventHandle handle;
		Event evt;
	};
	std::vector<Entry> entries;
	EventHandle uniqueHandle = 0;
};

// 여기다 cpp내용 작성한 이유 EventBus에 작성했음

template<class T>
Action<T>::Action()
{

}

template<class T>
EventHandle Action<T>::Subscribe(Event callback)
{
	EventHandle h = GetNewHandle();
	entries.push_back({ h, std::move(callback) });
	return h;
}

template<class T>
void Action<T>::UnSubscribe(EventHandle handle)
{
	std::erase_if(entries, [handle](const Entry& e) { return e.handle == handle; });
}

template<class T>
void Action<T>::Raise(T evt)
{
	auto copy = entries;
	for (auto& e : copy)
	{
		if (e.evt)
			e.evt(evt);
	}
}

template<class T>
void Action<T>::Clear()
{
	entries.clear();
}