#pragma once
#include "Weapon.h"

class Object;

// 번개 : 하늘에서 번개가 떨어짐 (가만히 있어도 다 죽게 만드는 무기)
class LightningWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
	void Update() override;
	void Reset() override;
public:
	float GetDamage() const override { return Weapon::GetDamage() + m_stackDamage; }
	void Hit(Vector2 pos);	// 낙뢰 연출(ThunderStrike)이 번개가 치는 순간에 부른다. 데미지와 연쇄
private:
	void Strike(Vector2 pos);
	void Chain(Object* start, vector<Object*>& hitEnemies);
	void AddStack(int hitCount);
	void SpawnStrikeEffect(Vector2 pos);
	void SpawnChainEffect(Vector2 start, Vector2 end);
public:
	// 연쇄 공격 (맞은 적에서 가까운 적에게 튕김)
	bool isChain = false;
	int chainCount = 2;					// 연쇄 횟수 (번개 하나가 튕기는 횟수)
	int chainBoltCount = 1;				// 연쇄 개수 (갈라져 나가는 번개 줄기 수)
	float chainRange = 120.f;			// 다음 적을 찾는 거리

	// 일정 시간마다 랜덤한 적에게 확정으로 번개
	bool isAutoStrike = false;
	float autoStrikeDelay = 2.f;

	// 적에게 맞출 때마다 데미지 증가 (전투마다 초기화)
	bool isStackDamage = false;
	float stackDamagePerHit = 0.1f;
	float maxStackDamage = 10.f;
private:
	float m_stackDamage = 0.f;
	float m_autoStrikeTimer = 0.f;
};
