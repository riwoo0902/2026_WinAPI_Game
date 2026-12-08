#include "pch.h"
#include "SwordWeapon.h"

void SwordWeapon::Init()
{

}

bool SwordWeapon::CanAttack()
{
	return m_lastAttackTime + attackSpeed <= Time::GetTime();
}

void SwordWeapon::Attack(Vector2 pos)
{
	m_lastAttackTime = Time::GetTime();

}
