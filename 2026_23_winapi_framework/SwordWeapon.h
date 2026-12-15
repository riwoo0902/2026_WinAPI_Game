#pragma once
#include "Weapon.h"

class Object;

// 검 : 한바퀴 돌면서 범위 안의 적을 한방에 쓸어버림
class SwordWeapon : public Weapon
{
public:
	void Init() override;
	bool CanAttack() override;
	void Attack(Vector2 pos) override;
	void Update() override;
	void Reset() override;
private:
	void SwordAttack(Vector2 pos);
	void SpawnSwordEffect(Vector2 pos);
public:
	// 한번 돌 때 다른 곳(랜덤 적 위치)에서도 회전
	bool isAdditionalAttack = false;
	int AdditionalAttack = 1;			// 추가로 도는 횟수

	// 확률적으로 추가 회전 (같은 자리에서 한번 더)
	bool isExtraSpin = false;
	float extraSpinChance = 0.2f;		// 0 ~ 1
	float extraSpinDelay = 0.15f;		// 추가 회전까지 걸리는 시간
private:
	struct ExtraSpin
	{
		Vector2 pos;
		float time;
	};
	vector<ExtraSpin> m_extraSpins;
};
