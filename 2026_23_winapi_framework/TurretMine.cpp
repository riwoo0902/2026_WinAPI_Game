#include "pch.h"
#include "TurretMine.h"
#include "TurretWeapon.h"
#include "WeaponManager.h"
#include "EnemyManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Renderer.h"
#include "DeadFlag.h"

TurretMine::TurretMine()
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"TurretMine");
	SetSize({ 16, 16 });
}

void TurretMine::Update()
{
	for (Object* enemy : GET_SINGLE(EnemyManager)->GetEnemies())
	{
		if (enemy->IsDead() || !enemy->IsActive())
			continue;
		if (!Math::InCircle(GetPos(), GetSize().x / 2,
			enemy->GetPos(), enemy->GetSize().x / 2))
			continue;

		Explode();
		return;
	}
}

void TurretMine::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, m_texture, GetPos(), GetSize());
}

void TurretMine::Explode()
{
	Destroy();

	TurretWeapon* weapon = GET_SINGLE(WeaponManager)->turret;
	if (weapon == nullptr)
		return;

	Weapon::CircleAttack(GetPos(), weapon->mineExplodeRadius, weapon->GetDamage());

	// Æø¹ß ÀÌÆåÆ®
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return;

	Object* effect = scene->AddObject<Object>(Layer::Effect);
	effect->SetPos(GetPos());
	effect->SetSize({ weapon->mineExplodeRadius * 2, weapon->mineExplodeRadius * 2 });

	Renderer* render = effect->AddComponent<Renderer>();
	render->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"MineExplosion"));

	DeadFlag* flag = effect->AddComponent<DeadFlag>();
	flag->SetLifeTime(0.2f);
}
