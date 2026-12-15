#include "pch.h"
#include "TurretWeapon.h"
#include "Turret.h"
#include "SceneManager.h"
#include "Scene.h"

void TurretWeapon::Init()
{
	attackSpeed = 0.5f;
	radius = 80;
	Damage = 2;
}

bool TurretWeapon::CanAttack()
{
	return IsCoolTimeEnd();
}

void TurretWeapon::Attack(Vector2 pos)
{
	m_lastAttackTime = Time::GetTime();

	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	Turret* turret = scene->AddObject<Turret>(Layer::Default);	// Àû ¹Ø¿¡ ±ò¸®µµ·Ï
	turret->SetPos(pos);
	turret->Init(turretDuration);
}

void TurretWeapon::Reset()
{
	m_lastAttackTime = -1000.f;
}
