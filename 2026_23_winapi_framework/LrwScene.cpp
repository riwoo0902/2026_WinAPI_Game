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
#include "LineObject.h"
#include "SwordWeapon.h"
#include "LightningWeapon.h"
#include "GasWeapon.h"
#include "TurretWeapon.h"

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

	m_LightningChainEffectHandle = EventBus<LightningChainEffectEvt>::Subscribe(
		[this](LightningChainEffectEvt evt) {LightningChainEffect(evt.start, evt.end);});

	GET_SINGLE(WeaponManager)->Reset();
	UnlockAllWeapons();
	BuffAllWeapons();

	constexpr int START_ENEMY_COUNT = 300;
	for (int i = 0; i < START_ENEMY_COUNT; ++i)
		SpawnEnemie();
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

	constexpr float SPAWN_TIME = 0.1f;   // 0.3초마다

	m_spawnTimer += fDT;
	if (m_spawnTimer >= SPAWN_TIME)
	{
		m_spawnTimer -= SPAWN_TIME;
		SpawnEnemie();
		++m_spawnCount;
	}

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
	EventBus<LightningChainEffectEvt>::UnSubscribe(m_LightningChainEffectHandle);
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

void LrwScene::LightningChainEffect(Vector2 start, Vector2 end)
{
	LineObject* line = AddObject<LineObject>(Layer::Effect);
	line->SetLine(start, end);
	line->SetPen(GET_SINGLE(ResourceManager)->GetPen(PenType::Lightning));

	DeadFlag* flag = line->AddComponent<DeadFlag>();
	flag->SetLifeTime(0.15f);
}

// 테스트용 : 테크트리 업그레이드로 켜지는 무기 기능을 전부 켬
void LrwScene::UnlockAllWeapons()
{
	auto* wm = GET_SINGLE(WeaponManager);

	SwordWeapon* sword = wm->GetWeapon<SwordWeapon>(WeaponType::Sword);
	if (sword != nullptr)
	{
		sword->isAdditionalAttack = true;
		sword->isExtraSpin = true;
	}

	LightningWeapon* lightning = wm->GetWeapon<LightningWeapon>(WeaponType::Lightning);
	if (lightning != nullptr)
	{
		lightning->isChain = true;
		lightning->isAutoStrike = true;
		lightning->isStackDamage = true;
	}

	GasWeapon* gas = wm->GetWeapon<GasWeapon>(WeaponType::Gas);
	if (gas != nullptr)
	{
		gas->isDeathPool = true;
		gas->isPoolSlow = true;
	}

	TurretWeapon* turret = wm->GetWeapon<TurretWeapon>(WeaponType::Turret);
	if (turret != nullptr)
	{
		turret->isGun = true;
	}
}

// 테스트용 : 모든 무기 데미지 3배, 공격 속도 5배
void LrwScene::BuffAllWeapons()
{
	constexpr float DAMAGE_RATE = 3.f;
	constexpr float ATTACK_SPEED_RATE = 5.f;

	// 무기는 싱글톤이라 씬에 다시 들어올 때마다 곱해지지 않도록 한번만
	static bool isBuffed = false;
	if (isBuffed)
		return;
	isBuffed = true;

	auto* wm = GET_SINGLE(WeaponManager);
	for (int i = 0; i <= (int)WeaponType::Turret; ++i)
	{
		Weapon* weapon = wm->GetWeapon((WeaponType)i);
		if (weapon == nullptr)
			continue;
		weapon->Damage *= DAMAGE_RATE;
		weapon->attackSpeed *= ATTACK_SPEED_RATE;
	}
}
