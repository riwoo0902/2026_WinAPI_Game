#pragma once
#include "Weapon.h"

// 독가스 : 원형 범위에 독가스 장판을 남김, 위에 있는 적은 계속 데미지를 입음
// Damage = 1틱 데미지
class GasWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
	void Reset() override;
public:
	void SpawnGas(Vector2 pos, bool isPool);		// 독가스 장판 생성 (기본공격, 독으로 죽은 적 공용)
	void OnEnemyKilled(Vector2 pos);	// 독으로 적이 죽었을 때 PoisonArea 에서 호출
public:
	float tickDelay = 0.5f;				// 데미지 간격

	// 깔린 독가스 유지 시간 (독 남는 잔상)
	float gasDuration = 2.f;
		
	// 독으로 죽은 적이 그 자리에 독가스 장판을 남김
	bool isDeathPool = false;

	// 독가스 장판 안에 있으면 이동속도 감소
	bool isPoolSlow = false;
	float poolSlowRate = 0.5f;			// 0.5 = 50% 감소
};
