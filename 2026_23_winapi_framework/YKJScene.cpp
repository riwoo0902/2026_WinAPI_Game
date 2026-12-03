#include "pch.h"
#include "YKJScene.h"
#include "SceneManager.h"
#include "CurrencyManager.h"
#include "Background.h"
#include "AttackRange.h"
#include "TestEnemy.h"
#include "EnemyManager.h"
#include "StatManager.h"

void YKJScene::Init()
{
	Object* bg = AddObject<Background>(Layer::BackGround);
	bg->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	bg->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });

	AddObject<AttackRange>(Layer::Player);
	SpawnEnemies();

	m_goldHandle = EventBus::Subscribe(
		CurrencyManager::GetEventName(CurrencyType::Gold), [this]() {Refresh();});
	m_diaHandle = EventBus::Subscribe(
		CurrencyManager::GetEventName(CurrencyType::Dia), [this]() {Refresh();});
	m_resultText = L"";
	Refresh();
}

void YKJScene::OnUpdate()
{
	auto* cm = GET_SINGLE(CurrencyManager);

	if (GET_KEYDOWN(Key::NUM1))
		cm->Add(CurrencyType::Gold, 10);
	if (GET_KEYDOWN(Key::NUM2))
		m_resultText = cm->Spend(CurrencyType::Gold, 25) ? L"Spend 25 : OK" : L"Spend 25 : FAIL";
	if (GET_KEYDOWN(Key::NUM3))
		cm->Add(CurrencyType::Dia, 1);
	if (GET_KEYDOWN(Key::NUM4))
		cm->Reset(CurrencyType::Gold);
	if (GET_KEYDOWN(Key::NUM5))
	{
		float bonus = cm->GetBonus(CurrencyType::Gold) > 0.f ? 0.f : 0.5f;
		cm->SetBonus(CurrencyType::Gold, bonus);
		Refresh();
	}

	if (GET_KEYDOWN(Key::NUM6))
		SpawnEnemies();
	if (GET_KEYDOWN(Key::NUM7))
		GET_SINGLE(StatManager)->Add(StatType::Damage, 1.f);
	if (GET_KEYDOWN(Key::NUM8))
		GET_SINGLE(StatManager)->Add(StatType::Range, 8.f);

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void YKJScene::OnRender(HDC hdc)
{
	COLORREF color = RGB(255, 255, 255);
	Utils::DrawTextColor(hdc, { 20, 20 }, L"YKJ Scene", color);
	Utils::DrawTextColor(hdc, { 20, 50 }, m_goldText, color);
	Utils::DrawTextColor(hdc, { 20, 70 }, m_diaText, color);
	Utils::DrawTextColor(hdc, { 20, 100 }, m_resultText, color);

	auto* stat = GET_SINGLE(StatManager);
	wstring statText = std::format(L"Kill : {}   Damage : {}   Range : {}",
		GET_SINGLE(EnemyManager)->GetKillCount(),
		(int)stat->Get(StatType::Damage), (int)stat->Get(StatType::Range));
	Utils::DrawTextColor(hdc, { 20, 130 }, statText, color);

	Utils::DrawTextColor(hdc, { 20, 280 }, L"Click: Attack   6: Spawn   7: Damage +1   8: Range +8", color);
	Utils::DrawTextColor(hdc, { 20, 300 }, L"1: Gold +10   2: Spend 25   3: Dia +1", color);
	Utils::DrawTextColor(hdc, { 20, 320 }, L"4: Reset Gold   5: Bonus 50%   ESC: Title", color);
}

void YKJScene::OnRelease()
{
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Gold), m_goldHandle);
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Dia), m_diaHandle);
}

void YKJScene::SpawnEnemies()
{
	for (int y = 0; y < 3; ++y)
	{
		for (int x = 0; x < 6; ++x)
		{
			Object* enemy = AddObject<TestEnemy>(Layer::Enemy);
			enemy->SetPos({ 280 + x * 55, 80 + y * 55 });
		}
	}
}

void YKJScene::Refresh()
{
	auto* cm = GET_SINGLE(CurrencyManager);
	int bonus = (int)(cm->GetBonus(CurrencyType::Gold) * 100.f);
	m_goldText = std::format(L"Gold : {}  (Total {}, Bonus {}%)",
		cm->Get(CurrencyType::Gold), cm->GetTotal(CurrencyType::Gold), bonus);
	m_diaText = std::format(L"Dia : {}", cm->Get(CurrencyType::Dia));
}
