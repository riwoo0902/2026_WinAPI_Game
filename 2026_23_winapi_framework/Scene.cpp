#include "pch.h"
#include "Scene.h"
#include "Object.h"
#include "IUIObject.h"

Scene::~Scene()
{

}

void Scene::Flush()
{
	RemoveDeadObjects();

	// 생성
	for (auto& pending : m_pendingObjs)
	{
		auto ptr = std::move(pending.obj);
		if (dynamic_cast<IUIObject*>(ptr.get()) == nullptr) {
			m_objects[(UINT)pending.layer].push_back(std::move(ptr));
		}
		else {
			m_uiObjects[(UINT)pending.layer].push_back(std::move(ptr));
		}
	}
	m_pendingObjs.clear();
}

void Scene::RemoveDeadObjects()
{
	vector<std::unique_ptr<Object>> dead;
	for (auto& layer : m_objects)
	{
		for (auto& obj : layer)
		{
			if (obj->IsDead())
				dead.push_back(std::move(obj));
		}
		std::erase(layer, nullptr);
	}
	for (auto& layer : m_uiObjects)
	{
		for (auto& obj : layer)
		{
			if (obj->IsDead())
				dead.push_back(std::move(obj));
		}
		std::erase(layer, nullptr);
	}
	dead.clear();
}

void Scene::Update()
{
	OnUpdate();

	for (auto& layer : m_objects)
	{
		for (size_t i = 0; i < layer.size(); ++i)
		{
			Object* obj = layer[i].get();
			if (!obj->IsActive())
				continue;
			obj->Update();
			obj->ComponentUpdate();
		}
	}

	for (auto& layer : m_uiObjects)
	{
		for (size_t i = 0; i < layer.size(); ++i)
		{
			Object* obj = layer[i].get();
			if (!obj->IsActive())
				continue;
			obj->Update();
			obj->ComponentUpdate();
		}
	}
}

void Scene::Render(HDC hdc)
{
	OnRender(hdc);

	auto byz = [](const std::unique_ptr<Object>& first,
		const std::unique_ptr<Object>& second)
		{
			return first->GetZOrder() < second->GetZOrder();
		};

	for (auto& layer : m_objects)
	{
		if (!std::is_sorted(layer.begin(), layer.end(), byz))
			std::stable_sort(layer.begin(), layer.end(), byz);

		for (auto& obj : layer)
		{
			if (!obj->IsActive() || obj->IsDead())
				continue;
			obj->Render(hdc);
			obj->ComponentRender(hdc); 
		}
	}

	for (auto& layer : m_uiObjects)
	{
		if (!std::is_sorted(layer.begin(), layer.end(), byz))
			std::stable_sort(layer.begin(), layer.end(), byz);

		for (auto& obj : layer)
		{
			if (!obj->IsActive() || obj->IsDead())
				continue;
			obj->Render(hdc);
			obj->ComponentRender(hdc);
		}
	}
}

void Scene::FixedUpdate(float dt)
{
	for (auto& layer : m_objects)
	{
		for (auto& obj : layer)
		{
			if (!obj->IsActive() || obj->IsDead())
				continue;
			obj->FixedUpdate(dt);              // 물리 넣기
			obj->ComponentFixedUpdate(dt);     // 물리 기반으로 거속시 반영
		}
	}
}

void Scene::Release()
{
	for (auto& layer : m_objects)
	{
		layer.clear();
	}

	for (auto& layer : m_uiObjects)
	{
		layer.clear();
	}
	
	OnRelease();
}
