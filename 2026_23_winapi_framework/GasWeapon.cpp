#include "pch.h"
#include "GasWeapon.h"
#include "PoisonArea.h"
#include "SceneManager.h"
#include "Scene.h"

void GasWeapon::Init()
{
	attackSpeed = 0.5f;
	radius = 48;
	Damage = 1;
}

bool GasWeapon::CanAttack()
{
	return IsCoolTimeEnd();
}

void GasWeapon::Attack(Vector2 pos)
{
	m_lastAttackTime = Time::GetTime();

	SpawnGas(pos);
}

void GasWeapon::Reset()
{
	m_lastAttackTime = -1000.f;
}

void GasWeapon::SpawnGas(Vector2 pos)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	PoisonArea* gas = scene->AddObject<PoisonArea>(Layer::Effect);
	gas->SetPos(pos);
	gas->Init(radius, gasDuration);
}

void GasWeapon::OnEnemyKilled(Vector2 pos)
{
	if (!isDeathPool)
		return;

	SpawnGas(pos);
}
