#pragma once
#include "Action.h"

template<class T>
class EventBus
{
	using Event = std::function<void(T)>;
public:
	static EventHandle Subscribe(Event callback);
	static void UnSubscribe(EventHandle handle);
	static void Raise(T evt);
	static void Clear();
private:
	//cpp 에서 stataic 작성하는게 귀찮으니 함수로 만들기
	static Action<T>& Events()
	{
		static Action<T> events;
		return events;
	}
};

// 빌드시 다른 cpp에서 EventBus.cpp가 컴파일 되기 전에 접근하면 
// 제너릭 매서드가 생성 되지 않아서 빌드 애러가 난다.
// 예시) 버튼 cpp에서 제너릭 이벤트 버스 호출 -> 이벤트 버스 cpp 아직 상태 모름
// -> 해더 파일 있으니까 그냥 넘어감 -> 결과적으로 함수 생성 X

template<class T>
EventHandle EventBus<T>::Subscribe(Event callback)
{
	EventHandle handle = Events().Subscribe(callback);
	return handle;
}

template<class T>
void EventBus<T>::UnSubscribe(EventHandle handle)
{
	Events().UnSubscribe(handle);
}

template<class T>
void EventBus<T>::Raise(T evt)
{
	Events().Raise(evt);
}

template<class T>
void EventBus<T>::Clear()
{
	Events().Clear();
}