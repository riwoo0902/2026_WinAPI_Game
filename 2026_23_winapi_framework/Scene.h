#pragma once
#include "Object.h"
#include "IUIObject.h"

template<typename T>
concept ObjectType = std::is_convertible_v<T*, Object*>;

struct PendingObject
{
	std::unique_ptr<Object> obj;
	Layer layer;
};

class Scene
{
public:
	Scene();
	virtual ~Scene();
	Scene(const Scene&) = default;
	Scene& operator = (const Scene&) = default;
public:
	virtual void Init() abstract;
	void Update();
	void FixedUpdate(float dt);
	void Render(HDC hdc);
	void Release();
	void RemoveDeadObjects();
	void Flush();
	void CameraShake(Vector2 power, float duration);
	void CameraShake(float power, float duration) { CameraShake(Vector2(power, power), duration); }

protected:
	virtual void OnUpdate() {}
	virtual void OnRender(HDC hdc) {}
	virtual void OnRelease() {}

public:
	template<ObjectType T>
	T* AddObject(Layer layer)
	{
	 	auto obj = std::make_unique<T>();
		//T* obj = new T;
		T* raw = obj.get();
		raw->SetLayer(layer);
		//m_objects[(UINT)layer].push_back(std::move(obj));
		m_pendingObjs.push_back({ std::move(obj), layer });
		return raw;
	}
private:
	void UseTransform(HDC hdc, XFORM& transform, bool value);
	void UpdateShake();
public:
	Vector2 cameraPos;
	Vector2 cameraZoom;
private:
	//vector<Object*> m_objects[(UINT)Layer::END];
	vector<std::unique_ptr<Object>> m_objects[(UINT)Layer::END];
	//vector<std::unique_ptr<Object>> m_uiObjects[(UINT)Layer::END];
	vector<PendingObject> m_pendingObjs;

	Vector2 m_shakePower;
	float m_shakeDuration = 0.f;
	float m_shakeRemain = 0.f;
	Vector2 m_shakeOffset;
};

