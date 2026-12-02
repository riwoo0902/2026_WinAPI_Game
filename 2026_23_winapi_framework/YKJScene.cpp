#include "pch.h"
#include "YKJScene.h"
#include "SceneManager.h"
#include "CurrencyManager.h"

void YKJScene::Init()
{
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

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
}

void YKJScene::OnRender(HDC hdc)
{
	Utils::DrawTextColor(hdc, { 20, 20 }, L"YKJ Scene");
	Utils::DrawTextColor(hdc, { 20, 50 }, m_goldText);
	Utils::DrawTextColor(hdc, { 20, 70 }, m_diaText);
	Utils::DrawTextColor(hdc, { 20, 100 }, m_resultText);

	Utils::DrawTextColor(hdc, { 20, 300 }, L"1: Gold +10   2: Spend 25   3: Dia +1");
	Utils::DrawTextColor(hdc, { 20, 320 }, L"4: Reset Gold   5: Bonus 50%   ESC: Title");
}

void YKJScene::OnRelease()
{
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Gold), m_goldHandle);
	EventBus::UnSubscribe(CurrencyManager::GetEventName(CurrencyType::Dia), m_diaHandle);
}

void YKJScene::Refresh()
{
	auto* cm = GET_SINGLE(CurrencyManager);
	int bonus = (int)(cm->GetBonus(CurrencyType::Gold) * 100.f);
	m_goldText = std::format(L"Gold : {}  (Total {}, Bonus {}%)",
		cm->Get(CurrencyType::Gold), cm->GetTotal(CurrencyType::Gold), bonus);
	m_diaText = std::format(L"Dia : {}", cm->Get(CurrencyType::Dia));
}
