#include "pch.h"
#include "LrwScene.h"
#include "SceneManager.h"
#include "CurrencyManager.h"
#include "Background.h"
#include "AttackRange.h"
#include "Slime.h"
#include "StatManager.h"
#include "WeaponManager.h"
#include "Animator.h"
#include "Renderer.h"
#include "DeadFlag.h"
#include "ResourceManager.h"

constexpr float ROUND_TIME = 30.f;

void LrwScene::Init()
{
	Object* bg = AddObject<Background>(Layer::BackGround);
	bg->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	bg->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });

	m_range = AddObject<AttackRange>(Layer::Player);

	m_spawnTimer = 0.f;
	m_spawnCount = 0;
	m_remainTime = ROUND_TIME;
	m_isGameEnd = false;

	m_swordEffectHandle = EventBus<SwordAttackEffectEvt>::Subscribe(
		[this](SwordAttackEffectEvt evt) {SwordEffect(evt.pos);});

	m_LightningEffectHandle = EventBus<LightningAttackEffectEvt>::Subscribe(
		[this](LightningAttackEffectEvt evt) {LightningEffect(evt.pos);});
}

void LrwScene::OnUpdate()
{
	auto* cm = GET_SINGLE(CurrencyManager);

	if (GET_KEYDOWN(Key::NUM1))
		cm->Add(CurrencyType::Gold, 10);
	if (GET_KEYDOWN(Key::NUM2))
		cm->Spend(CurrencyType::Gold, 25);
	if (GET_KEYDOWN(Key::NUM3))
		cm->Add(CurrencyType::Dia, 1);
	if (GET_KEYDOWN(Key::NUM4))
		cm->Reset(CurrencyType::Gold);
	if (GET_KEYDOWN(Key::NUM5))
	{
		float bonus = cm->GetBonus(CurrencyType::Gold) > 0.f ? 0.f : 0.5f;
		cm->SetBonus(CurrencyType::Gold, bonus);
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

	if (GET_KEYDOWN(Key::SPACE))
		CameraShake({200, 0}, 1);
}

void LrwScene::OnRender(HDC hdc)
{
	COLORREF color = RGB(255, 255, 255);
	Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 30, 20 },
		std::format(L"Time : {:.1f}", m_remainTime), color);

	if (m_isGameEnd)
	{
		Utils::DrawAlpha(hdc,
			{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
			{ WINDOW_WIDTH , WINDOW_HEIGHT },
			RGB(0, 0, 0), 180);
		Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 30, WINDOW_HEIGHT / 2 - 8 }, L"GameEnd", color);
	}
}

void LrwScene::OnRelease()
{
	EventBus<SwordAttackEffectEvt>::UnSubscribe(m_swordEffectHandle);
	EventBus<LightningAttackEffectEvt>::UnSubscribe(m_LightningEffectHandle);
}

void LrwScene::SpawnEnemie()
{
	Object* enemy = AddObject<Slime>(Layer::Enemy);
	enemy->SetPos(Vector2(rand() % WINDOW_WIDTH, rand() % WINDOW_HEIGHT));
}

void LrwScene::SwordEffect(Vector2 pos)
{
	Object* effect = AddObject<Object>(Layer::Effect);
	effect->SetPos(pos);

	Animator* animator = effect->AddComponent<Animator>();
	Animation* anim = animator->AddAnimation(L"SwordAttack", L"SwordSpin",
		{ 0, 0 }, { 150, 150 }, { 150, 0 }, 10, 0.03f, false);
	if (anim == nullptr)
	{
		effect->Destroy();
		return;
	}
	anim->SetEndEvent([effect]() { effect->Destroy(); });
	animator->Play(L"SwordAttack");
	effect->SetSize(animator->GetFrameSize());
}

void LrwScene::LightningEffect(Vector2 pos)
{
	Object* effect = AddObject<Object>(Layer::Effect);
	effect->SetPos(pos);

	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"LightningEffect");
	effect->SetSize({ 50, 50 });

	Renderer* render = effect->AddComponent<Renderer>();
	render->SetTexture(tex);

	DeadFlag* flag = effect->AddComponent<DeadFlag>();
	flag->SetLifeTime(0.5f);
}
