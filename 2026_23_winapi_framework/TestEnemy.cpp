#include "pch.h"
#include "TestEnemy.h"
#include "Health.h"
#include "BoxCollider.h"
#include "EnemyManager.h"
#include "CurrencyManager.h"

TestEnemy::TestEnemy()
{
	SetSize({ 20, 20 });
	AddComponent<BoxCollider>();

	Health* health = AddComponent<Health>(5);
	health->SetDeadEvent([]()
		{
			GET_SINGLE(CurrencyManager)->Add(CurrencyType::Gold, 10);
			GET_SINGLE(EnemyManager)->AddKill();
		});

	GET_SINGLE(EnemyManager)->Register(this);
}

TestEnemy::~TestEnemy()
{
	GET_SINGLE(EnemyManager)->Unregister(this);
}

void TestEnemy::Render(HDC hdc)
{
	Utils::DrawRect(hdc, GetPos(), GetSize());
}
