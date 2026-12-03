#include "pch.h"
#include "YKJScene.h"
#include "SceneManager.h"
#include "CurrencyManager.h"
#include "Background.h"
#include "AttackRange.h"
#include "Slime.h"
#include "EnemyManager.h"
#include "StatManager.h"

constexpr float ROUND_TIME = 30.f;

void YKJScene::Init()
{
	Object* bg = AddObject<Background>(Layer::BackGround);
	bg->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	bg->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });

	m_range = AddObject<AttackRange>(Layer::Player);

	m_spawnTimer = 0.f;
	m_spawnCount = 0;
	m_remainTime = ROUND_TIME;
	m_isGameEnd = false;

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
		SpawnEnemie();
	if (GET_KEYDOWN(Key::NUM7))
		GET_SINGLE(StatManager)->Add(StatType::Damage, 1.f);
	if (GET_KEYDOWN(Key::NUM8))
		GET_SINGLE(StatManager)->Add(StatType::Range, 8.f);

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");

	if (m_isGameEnd)
		return;

	m_remainTime -= fDT;
	if (m_remainTime <= 0.f)
	{
		m_remainTime = 0.f;
		m_isGameEnd = true;
		m_range->SetActive(false);
		return;
	}

	constexpr float SPAWN_TIME = 0.3f;   // 0.3ÃÊ¸¶´Ù

	m_spawnTimer += fDT;
	if (m_spawnTimer >= SPAWN_TIME)
	{
		m_spawnTimer -= SPAWN_TIME;
		SpawnEnemie();
		++m_spawnCount;
	}

}

void YKJScene::OnRender(HDC hdc)
{
	COLORREF color = RGB(255, 255, 255);
	Utils::DrawTextColor(hdc, { 20, 20 }, L"YKJ Scene", color);
	Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 30, 20 },
		std::format(L"Time : {:.1f}", m_remainTime), color);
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

	if (m_isGameEnd)
	{
		Utils::DrawAlpha(hdc,
			{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
			{ WINDOW_WIDTH , WINDOW_HEIGHT },
			RGB(0, 0, 0), 180);
		Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 30, WINDOW_HEIGHT / 2 - 8 }, L"GameEnd", color);
	}
}

void YKJScene::OnRelease()
{
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Gold), m_goldHandle);
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Dia), m_diaHandle);
}

void YKJScene::SpawnEnemie()
{
	Object* enemy = AddObject<Slime>(Layer::Enemy);
	enemy->SetPos(Vector2(rand() % WINDOW_WIDTH, rand() % WINDOW_HEIGHT));
}

void YKJScene::Refresh()
{
	auto* cm = GET_SINGLE(CurrencyManager);
	int bonus = (int)(cm->GetBonus(CurrencyType::Gold) * 100.f);
	m_goldText = std::format(L"Gold : {}  (Total {}, Bonus {}%)",
		cm->Get(CurrencyType::Gold), cm->GetTotal(CurrencyType::Gold), bonus);
	m_diaText = std::format(L"Dia : {}", cm->Get(CurrencyType::Dia));
}
