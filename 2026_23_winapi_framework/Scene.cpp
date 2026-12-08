#include "pch.h"
#include "Scene.h"
#include "Object.h"
#include "IUIObject.h"

Scene::Scene()
	: cameraZoom({ 1, 1 })
{

}

Scene::~Scene()
{

}

void Scene::Flush()
{
	RemoveDeadObjects();

	// 생성
	for (auto& pending : m_pendingObjs)
	{
		m_objects[(UINT)pending.layer].push_back(std::move(pending.obj));
		/*auto ptr = std::move(pending.obj);
		m_objects[(UINT)pending.layer].push_back(std::move(ptr));
		if (dynamic_cast<IUIObject*>(ptr.get()) == nullptr) {
			m_objects[(UINT)pending.layer].push_back(std::move(ptr));
		}
		else {
			m_uiObjects[(UINT)pending.layer].push_back(std::move(ptr));
		}*/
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
	/*for (auto& layer : m_uiObjects)
	{
		for (auto& obj : layer)
		{
			if (obj->IsDead())
				dead.push_back(std::move(obj));
		}
		std::erase(layer, nullptr);
	}*/
	dead.clear();
}

void Scene::Update()
{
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

	/*for (auto& layer : m_uiObjects)
	{
		for (size_t i = 0; i < layer.size(); ++i)
		{
			Object* obj = layer[i].get();
			if (!obj->IsActive())
				continue;
			obj->Update();
			obj->ComponentUpdate();
		}
	}*/

	OnUpdate();
}

void Scene::Render(HDC hdc)
{
	XFORM transform = {}; // 모든 그리기에 XFORM(행렬 연산)을 추가 해서 그려지는 위치나 방향을 변경

	transform.eM11 = cameraZoom.x; // 확대 배율x (scale)
	transform.eM22 = cameraZoom.y; // 확대 배율y (scale)

	transform.eDx = -cameraPos.x; // offset.x (pos)
	transform.eDy = -cameraPos.y; // offset.y (pos)

	UseTransform(hdc, transform, true);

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

			bool uiObject = obj->IsUIObject();
			
			if (uiObject)
			{
				UseTransform(hdc, transform, false);
			}

			obj->Render(hdc);
			obj->ComponentRender(hdc);
			
			if (uiObject)
			{
				UseTransform(hdc, transform, true);
			}
		}
	}

	UseTransform(hdc, transform, false);

	/*for (auto& layer : m_uiObjects)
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
	}*/

	OnRender(hdc);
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

	/*for (auto& layer : m_uiObjects)
	{
		layer.clear();
	}*/
	
	OnRelease();
}

void Scene::UseTransform(HDC hdc, XFORM& transform, bool use)
{
	if (use)
	{
		::SetGraphicsMode(hdc, GM_ADVANCED); // Transform이 적용 가능하도록 모드 변경
		::SetWorldTransform(hdc, &transform); // 실제 Transform 적용
	}
	else
	{
		::ModifyWorldTransform(hdc, nullptr, MWT_IDENTITY);// 실제 Transform 적용 해제
		::SetGraphicsMode(hdc, GM_COMPATIBLE); // Transform적용을 비활성화 하도록 모드 변경
	}
}