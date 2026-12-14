#pragma once
#include "Weapon.h"

// 터렛 : 공격하면 그 자리에 터렛을 설치
// 업글 전 : 터렛이 범위 안에 지뢰를 깔고, 적이 밟으면 터짐
// 업글 후 : 범위 안의 적에게 총알 발사
// radius = 터렛 범위 (지뢰를 까는 범위 / 총을 쏘는 범위)
// attackSpeed = 터렛 설치 속도, Damage = 지뢰 폭발, 총알 데미지
class TurretWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
	void Reset() override;
public:
	float turretAttackSpeed = 1.f;		// 터렛이 초당 지뢰를 까는 / 총을 쏘는 횟수
	float turretDuration = 5.f;			// 터렛 유지 시간

	// 지뢰 (업글 전) : 밟힐 때까지 계속 남아있음
	float mineExplodeRadius = 24.f;		// 터질 때 피해 범위

	// 최종 업글 : 지뢰 대신 총알 발사
	bool isGun = false;
	float bulletSpeed = 400.f;
};
