#include "pch.h"
#include "Enemy.h"
#include "BoxCollider.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Splash.h"

Enemy::Enemy()
	: m_formation(nullptr)
{
	AddComponent<BoxCollider>();
}

void Enemy::Update()
{
	if(m_formation != nullptr)
		SetPos(m_formation->GetPos() + m_offset);
	
}

void Enemy::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}

void Enemy::OnCollisionEnter(Collider* other)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	Splash* splash = scene->AddObject<Splash>(Layer::Effect);
	splash->SetPos(GetPos());
}

void Enemy::OnCollisionStay(Collider* other)
{

}

void Enemy::OnCollisionExit(Collider* other)
{

}
