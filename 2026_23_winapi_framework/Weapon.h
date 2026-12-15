#pragma once

class Object;

class Weapon
{
public:
	virtual ~Weapon() = default;
public:
	virtual void Init() abstract;
	virtual bool CanAttack() abstract;
	virtual void Attack(Vector2 pos) abstract;
	virtual void Update() {}	// 현재 무기일 때 매 프레임 (자동 공격, 지연 공격용)
	virtual void Reset() {}		// 전투 시작할 때 전투 중 쌓인 값 초기화
public:
	// 원 범위 안의 적에게 데미지, 맞은 적 목록 반환
	static vector<Object*> CircleAttack(Vector2 pos, float radius, float damage);
protected:
	bool IsCoolTimeEnd() const;
public:
	float radius = 0.f;
	float Damage = 0.f;
	float attackSpeed = 1.f;	// 초당 공격 횟수 (올릴수록 빨라짐)
	bool canUse = false;
protected:
	float m_lastAttackTime = -1000.f;
};
