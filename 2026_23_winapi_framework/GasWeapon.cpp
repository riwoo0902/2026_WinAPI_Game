#include "pch.h"
#include "GasWeapon.h"
#include "PoisonArea.h"
#include "GasEffect.h"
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

	SpawnGas(pos, false);
}

void GasWeapon::Reset()
{
	m_lastAttackTime = -1000.f;
}

void GasWeapon::SpawnGas(Vector2 pos, bool isPool)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	PoisonArea* gas = scene->AddObject<PoisonArea>(Layer::Effect);
	gas->SetPos(pos);
	gas->Init(GetRadius(), gasDuration);

	// 그림은 GasEffect가 따로 맡는다 (isPool이 true면 독 장판 그림, false면 독가스 그림)
	GasEffect* effect = scene->AddObject<GasEffect>(Layer::Effect);
	effect->SetPos(pos);
	effect->Play(GetRadius(), gasDuration, isPool);
}

void GasWeapon::OnEnemyKilled(Vector2 pos)
{
	if (!isDeathPool)
		return;

	SpawnGas(pos, true);
}
