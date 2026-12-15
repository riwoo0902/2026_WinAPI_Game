#include "pch.h"
#include "Object.h"
#include "IUIObject.h"

Object::Object()
	: m_pos{}
	, m_size{}
	, m_active(true)
	, isCheckUIObject(false)
	, isUIObject(false)
	, m_id(CreateId())
{
	
}

Object::~Object()
{
	m_components.clear();
}

void Object::ComponentUpdate()
{
	for (auto& com : m_components)
		com->Update();
}

void Object::ComponentRender(HDC hdc)
{
	auto byz = [](const std::unique_ptr<Component>& first,
		const std::unique_ptr<Component>& second)
		{
			return first->GetZOrder() < second->GetZOrder();
		};

	if (!std::is_sorted(m_components.begin(), m_components.end(), byz))
		std::stable_sort(m_components.begin(), m_components.end(), byz);

	for (auto& com : m_components)
		com->Render(hdc);
}

void Object::ComponentFixedUpdate(float dt)
{
	for (auto& comp : m_components)
		comp->FixedUpdate(dt);
}

bool Object::IsUIObject()
{
	if (isCheckUIObject)
		return isUIObject;
	isCheckUIObject = true;
	isUIObject = dynamic_cast<IUIObject*>(this) != nullptr;
	return isUIObject;
};
//생성자에서 isUIObject = dynamic_cast<IUIObject*>(this) != nullptr를 실행시
//현재 완전이 생성된것이 아니라거 무조권 false(this가 nullptr임)
//그래서 처음 값을 가져올때 계산하고 가져옴
