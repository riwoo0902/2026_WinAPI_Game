#include "pch.h"
#include "Turret.h"
#include "TurretMine.h"
#include "TurretBullet.h"
#include "TurretWeapon.h"
#include "WeaponManager.h"
#include "EnemyManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Scene.h"

Turret::Turret()
{
	m_texture = GET_SINGLE(ResourceManager)->GetTexture(L"Turret");
	SetSize({ 32, 32 });
}

void Turret::Init(float duration)
{
	m_remain = duration;
}

void Turret::Update()
{
	m_remain -= fDT;
	if (m_remain <= 0.f)
	{
		Destroy();
		return;
	}

	TurretWeapon* weapon = GET_SINGLE(WeaponManager)->turret;
	if (weapon == nullptr || weapon->turretAttackSpeed <= 0.f)
		return;

	m_attackTimer += fDT;
	if (m_attackTimer < 1.f / weapon->turretAttackSpeed)
		return;

	// 쏠 적이 없으면 타이머를 유지해서 적이 들어오자마자 쏨
	bool isAttacked = weapon->isGun ? Shoot(weapon) : LayMine(weapon);
	if (isAttacked)
		m_attackTimer = 0.f;
}

void Turret::Render(HDC hdc)
{
	Utils::DrawTextureRotated(hdc, m_texture, GetPos(), GetSize(), GetAngle());
}

bool Turret::LayMine(TurretWeapon* weapon)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return false;

	float angle = DegToRad(rand() % 360);// value / 180.f * PI; 
	// 각도를 라디안 으로 번환 -> 범위 0 <= angle < 2 * PI
	
	// 위 요약 -> 원은 반지름의 절반까지의 원의 넓이는 천제의 1/4 뿐이라서 
	// 거리를 그냥 랜덤을 돌리면 면적당 지뢰수가 일정하지 않고 중앙에 지뢰가 몰리게 된다.
	// 그래서 sqrt으로 제곱근을 구해서 면적당지뢰수를 일정하게 한다. 
	float dist = weapon->GetRadius() * std::sqrt((rand() % 1001) / 1000.f);

	// 삼각함수
	Vector2 pos = GetPos() + Vector2{ std::cos(angle), std::sin(angle) } * dist;

	TurretMine* mine = scene->AddObject<TurretMine>(Layer::Default);
	mine->SetPos(pos);
	return true;
}

bool Turret::Shoot(TurretWeapon* weapon)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return false;

	// 범위 안에서 가장 가까운 적
	Object* target = nullptr;
	float nearest = 0.f;
	for (Object* enemy : GET_SINGLE(EnemyManager)->GetEnemies())
	{
		if (enemy->IsDead() || !enemy->IsActive())
			continue;
		if (!Math::InCircle(GetPos(), weapon->GetRadius(),
			enemy->GetPos(), enemy->GetSize().x / 2))
			continue;

		float dist = (enemy->GetPos() - GetPos()).LengthSquared();
		if (target != nullptr && dist >= nearest)
			continue;
		nearest = dist;
		target = enemy;
	}
	if (target == nullptr)
		return false;

	Vector2 dir = (target->GetPos() - GetPos()).Normalized();
	SetAngle(RadToDeg(std::atan2(dir.y, dir.x)));

	TurretBullet* bullet = scene->AddObject<TurretBullet>(Layer::PlayerBullet);
	bullet->SetPos(GetPos());
	bullet->Init(dir, weapon->bulletSpeed, weapon->GetRadius() * 1.5f);
	return true;
}
