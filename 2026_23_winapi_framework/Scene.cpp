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
	UpdateShake();
}

void Scene::CameraShake(Vector2 power, float duration)
{
	if (duration <= 0.f)
		return;
	if (m_shakeRemain > 0.f)
	{
		Vector2 cur = m_shakePower * (m_shakeRemain / m_shakeDuration);
		if (power.LengthSquared() < cur.LengthSquared())
			return;
	}
	m_shakePower = power;
	m_shakeDuration = duration;
	m_shakeRemain = duration;
}

void Scene::UpdateShake()
{
	if (m_shakeRemain <= 0.f)
	{
		m_shakeOffset = {};
		return;
	}

	m_shakeRemain -= Time::GetUnscaledDT();
	float t = std::max(m_shakeRemain / m_shakeDuration, 0.f);
	Vector2 power = m_shakePower * t;

	float rx = (float)rand() / RAND_MAX * 2.f - 1.f;
	float ry = (float)rand() / RAND_MAX * 2.f - 1.f;
	m_shakeOffset = Vector2(rx * power.x, ry * power.y);
}

void Scene::Render(HDC hdc)
{
	XFORM transform = {}; // 모든 그리기에 XFORM(행렬 연산)을 추가 해서 그려지는 위치나 방향을 변경

	transform.eM11 = cameraZoom.x; // 확대 배율x (scale)
	transform.eM22 = cameraZoom.y; // 확대 배율y (scale)

	transform.eDx = -cameraPos.x + m_shakeOffset.x; // offset.x (pos)
	transform.eDy = -cameraPos.y + m_shakeOffset.y; // offset.y (pos)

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
	
	m_shakeRemain = 0.f;
	m_shakeOffset = {};
	OnRelease();
}

void Scene::UseTransform(HDC hdc, XFORM& transform, bool use)
{
	if (use)
	{
		::SetGraphicsMode(hdc, GM_ADVANCED); // Transform이 적용 가능하도록 모드 변경
		// GM_ADVANCED는 월드 변환 가능한 모드
		::SetWorldTransform(hdc, &transform); // 실제 XFORM(행렬) 적용
	}
	else
	{
		::ModifyWorldTransform(hdc, nullptr, MWT_IDENTITY);// 실제 Transform 적용 해제
		//ModifyWorldTransform는 변환(XFORM)을 수정하는 함수(모드는 총 3개 있음)
		//MWT_IDENTITY(변환 제거, 제거하는 거라 XFORM이 필요없어서 nullptr 넣음)
		// 아래 2개는 변환을 추가하는거
		// (실제로는 행렬(XFORM)을 곱해서 하나의 새로운 행렬로 만듬)
		// MWT_LEFTMULTIPLY: 새 변환이 먼저, 그다음 기존 변환
		// MWT_RIGHTMULTIPLY: 기존 변환이 먼저, 새 변환이 나중
		::SetGraphicsMode(hdc, GM_COMPATIBLE); // Transform적용을 비활성화 하도록 모드 변경
		//기본값 GM_COMPATIBLE는 옛날 Windows 호환 모드라 월드 변환 불가능
	}
}