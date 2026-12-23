#include "pch.h"
#include "YKJScene.h"
#include "SceneManager.h"
#include "CurrencyManager.h"
#include "Renderer.h"
#include "Cloud.h"
#include "BattleArea.h"
#include "AttackRange.h"
#include "Slime.h"
#include "StatManager.h"
#include "WeaponManager.h"
#include "LightningWeapon.h"   // [테스트용] 아래 번개 무기 장착 줄과 같이 지운다
#include "ResourceManager.h"
#include "EnemyManager.h"
#include "GoldUI.h"
#include "IrisEffect.h"
#include "RoundIntro.h"
#include "SoundManager.h"
#include "VolumeUI.h"
#include "KillGauge.h"

const int FIRST_TARGET = 10;            // 1라운드에 잡아야 하는 수
const float TARGET_RATE = 1.3f;         // 라운드가 넘어갈 때마다 목표 수에 곱해지는 배율 (1.3 = 30%씩 늘어난다)
const float BURST_SPAWN_TIME = 0.05f;   // 슬라임이 따다닥 나오는 간격
const int MAX_ENEMY_STEP = 5;           // 라운드가 넘어갈 때마다 늘어나는 최대 수
const int MAX_ENEMY_LIMIT = 80;         // 아무리 높은 라운드여도 이 수를 넘기지 않는다 (너무 많으면 느려진다)
const int ROUND_SPAWN_STEP = 3;         // 라운드가 시작될 때 한꺼번에 나오는 수 = 이 값 x 라운드 수
const long long FIRST_ENEMY_HP = 5;     // 1라운드 슬라임 체력
const float ENEMY_HP_RATE = 1.2f;       // 라운드가 넘어갈 때마다 슬라임 체력에 곱해지는 배율
const float END_WAIT_TIME = 2.f;        // GameEnd를 보여 준 뒤 메뉴로 넘어가기까지의 시간

// 라운드 시간, 처음 슬라임 수, 다시 채우는 속도는 테크트리 공용 스탯(StatManager)에서 읽는다
static float GetRoundTime() { return GET_SINGLE(StatManager)->Get(StatType::RoundTime); }
static int GetStartEnemy() { return std::max(1, (int)GET_SINGLE(StatManager)->Get(StatType::StartSlimeCount)); }
static float GetRefillTime() { return 1.f / std::max(0.1f, GET_SINGLE(StatManager)->Get(StatType::SlimeSpawnSpeed)); }

void YKJScene::Init()
{
	GET_SINGLE(WeaponManager)->Reset();

	// Background는 화면에 고정되는 UI라서 카메라 확대가 안 먹는다
	// 라운드 시작 연출에서 같이 확대되도록 일반 오브젝트에 그림을 붙여서 쓴다
	Object* bg = AddObject<Object>(Layer::BackGround);
	bg->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	bg->SetSize({ WINDOW_WIDTH, WINDOW_HEIGHT });
	bg->AddComponent<Renderer>()->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"BattleBackGround"));

	constexpr int CLOUD_COUNT = 3;
	for (int i = 0; i < CLOUD_COUNT; ++i)
	{
		Cloud* cloud = AddObject<Cloud>(Layer::BackGround);
		cloud->SetPos(Vec2(rand() % WINDOW_WIDTH, rand() % WINDOW_HEIGHT));
		cloud->SetSpeed(15.f + i * 5.f);
	}

	// 화면 오른쪽 위에 지금 가진 골드 표시
	GoldUI* goldUI = AddObject<GoldUI>(Layer::UI);
	goldUI->SetPos({ WINDOW_WIDTH - 140, 30 });

	// 화면 위쪽 가운데에 처치 게이지. 라운드 시작 연출 동안은 숨겨 둔다
	m_gauge = AddObject<KillGauge>(Layer::UI);
	m_gauge->SetPos({ WINDOW_WIDTH / 2, 58 });
	m_gauge->SetActive(false);

	m_range = AddObject<AttackRange>(Layer::Player);
	m_range->SetActive(false);   // 라운드 시작 연출 동안은 공격 못 하게

	// 까만 화면에서 원 모양으로 열리면서 시작한다
	// 다른 UI까지 전부 가려야 해서 같은 층에서 순서(ZOrder)를 가장 높게 준다
	m_iris = AddObject<IrisEffect>(Layer::UI);
	m_iris->SetZOrder(100);
	m_iris->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	m_iris->Open();

	// 라운드 시작 연출. 씬의 카메라를 확대했다가 되돌리고, 어두운 판과 글씨를 그린다
	// 골드 표시는 덮고 화면을 여는 효과(m_iris)에는 가려지도록 순서를 그 사이로 준다
	m_intro = AddObject<RoundIntro>(Layer::UI);
	m_intro->SetZOrder(50);

	// 전투에 들어올 때마다 1라운드부터 다시 시작한다
	m_round = 1;
	m_intro->Play(m_round);

	m_spawnTimer = 0.f;
	m_spawnCount = 0;
	m_remainTime = GetRoundTime();
	m_state = BattleState::Intro;
	m_stateTimer = 0.f;

	// 전투 배경음악. 끝나면 알아서 처음부터 다시 나온다
	// 소리 크기는 타이틀에서 정한 단계를 그대로 쓴다
	VolumeUI::Apply(VolumeType::BGM);
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\battle_bgm.ogg");

	// [테스트용] 낙뢰 연출을 확인하려고 번개 무기를 바로 들고 시작한다. 확인이 끝나면 이 두 줄을 지운다
	//GET_SINGLE(WeaponManager)->lightning->canUse = true;
	//GET_SINGLE(WeaponManager)->SetWeapon(WeaponType::Lightning);
	//// [테스트용] 연쇄 번개도 강화 없이 바로 켠다. 위의 두 줄과 같이 지운다
	//GET_SINGLE(WeaponManager)->lightning->isChain = true;
	//// [테스트용] 일정 시간마다 저절로 떨어지는 번개도 바로 켠다. 위의 줄들과 같이 지운다
	//GET_SINGLE(WeaponManager)->lightning->isAutoStrike = true;
}

void YKJScene::OnRelease()
{
	// 전투 화면을 떠날 때 배경음악을 끈다
	GET_SINGLE(SoundManager)->StopBGM();
}

void YKJScene::OnUpdate()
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
		GET_SINGLE(StatManager)->Add(StatType::Range, 0.2f);   // 범위는 배율이라 0.2씩 올린다

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");

	m_stateTimer += fDT;

	if (m_state == BattleState::End)
	{
		// 끝난 화면을 잠깐 보여 준 뒤 메뉴로 넘어간다
		if (m_stateTimer >= END_WAIT_TIME)
			GET_SINGLE(SceneManager)->LoadScene(L"Menu");
		return;
	}

	if (m_state == BattleState::Intro)
	{
		IntroUpdate();
		return;
	}

	// 목표 수만큼 잡은 순간 바로 다음 라운드로 넘어간다 (막대가 차는 것은 뒤따라오는 연출이다)
	// 시간이 끝나는 순간에 다 잡은 것도 인정하도록 시간보다 먼저 확인한다
	// 한 번에 많이 잡아서 목표를 넘겼으면, 남은 수는 다음 라운드에 이어서 센다
	if (m_gauge->IsCleared())
	{
		NextRound();
		return;
	}

	m_remainTime -= fDT;
	if (m_remainTime <= 0.f)
	{
		m_remainTime = 0.f;
		m_state = BattleState::End;
		m_stateTimer = 0.f;
		m_range->SetActive(false);
		return;
	}

	// 라운드가 막 시작돼서 아직 다 안 나왔으면 하나씩 빠르게 채운다
	if (m_spawnCount < GetStartEnemy())
	{
		BurstSpawn();
		return;
	}

	// 다 나온 뒤에는, 잡혀서 자리가 비면 정해진 간격(기본 0.3초)마다 하나씩 다시 채운다
	const float spawnTime = GetRefillTime();

	m_spawnTimer += fDT;
	if (m_spawnTimer >= spawnTime)
	{
		m_spawnTimer -= spawnTime;
		if ((int)GET_SINGLE(EnemyManager)->GetEnemies().size() < GetMaxEnemy())
			SpawnEnemie();
	}
}

void YKJScene::NextRound()
{
	++m_round;

	// 시간은 더하지 않고 처음 값으로 다시 맞춘다. 막대는 꽉 찬 뒤에 알아서 다음 라운드 것으로 바뀐다
	m_remainTime = GetRoundTime();
	m_gauge->NextRound(GetTargetKill(), m_round);

	// 남아 있는 슬라임은 그대로 두고, 라운드 수에 비례한 만큼을 한꺼번에 더 내보낸다
	// 2라운드 6마리, 3라운드 9마리 ... 단, 이번 라운드의 최대 수는 넘기지 않는다
	int spawnCount = ROUND_SPAWN_STEP * m_round;
	for (int i = 0; i < spawnCount; ++i)
	{
		if ((int)GET_SINGLE(EnemyManager)->GetEnemies().size() >= GetMaxEnemy())
			break;

		SpawnEnemie();
	}

	m_spawnTimer = 0.f;
}

int YKJScene::GetMaxEnemy() const
{
	// 1라운드 30마리, 2라운드 35마리, 3라운드 40마리 ... 한도(80마리)까지만 늘어난다
	// 처음 슬라임 수 업그레이드로 한도보다 많아지면 그 수까지는 허용한다
	int startEnemy = GetStartEnemy();
	int maxEnemy = startEnemy + MAX_ENEMY_STEP * (m_round - 1);
	return std::min(maxEnemy, std::max(MAX_ENEMY_LIMIT, startEnemy));
}

void YKJScene::BurstSpawn()
{
	// 정해진 간격(0.05초)마다 한 마리씩, 최대 수가 될 때까지 내보낸다
	// 한 프레임이 그 간격보다 길면 여러 마리를 한꺼번에 내보내야 해서 while로 돌린다
	m_spawnTimer += fDT;
	const int startEnemy = GetStartEnemy();
	while (m_spawnTimer >= BURST_SPAWN_TIME && m_spawnCount < startEnemy)
	{
		m_spawnTimer -= BURST_SPAWN_TIME;
		SpawnEnemie();
		++m_spawnCount;
	}
}

int YKJScene::GetTargetKill() const
{
	// 1라운드의 목표 수에서 시작해서, 라운드가 하나 넘어갈 때마다 배율을 한 번씩 곱한다
	// 같은 배율을 계속 곱하기 때문에 뒤로 갈수록 늘어나는 양이 점점 커진다
	// 10 -> 13 -> 16 -> 21 -> 28 -> 37 -> 48 -> 62 -> 81 -> 106 ...
	float target = (float)FIRST_TARGET;
	for (int i = 1; i < m_round; ++i)
		target *= TARGET_RATE;

	// 소수점 아래는 버리고 정수로 쓴다
	return (int)target;
}

void YKJScene::IntroUpdate()
{
	// 화면이 멀어지기 시작할 때(연출 시작 0.3초 뒤)부터, 어두운 동안 슬라임이 따다닥 나온다
	const float SPAWN_START_TIME = 0.3f;

	if (m_stateTimer >= SPAWN_START_TIME && m_spawnCount < GetStartEnemy())
		BurstSpawn();

	// 연출이 끝나서 화면이 밝아지면 그때부터 공격할 수 있고 시간이 흐른다
	if (!m_intro->IsPlaying())
	{
		m_state = BattleState::Play;
		m_stateTimer = 0.f;
		m_spawnTimer = 0.f;
		m_range->SetActive(true);
		m_gauge->Start(GetTargetKill());
		m_gauge->SetActive(true);
	}
}

void YKJScene::OnRender(HDC hdc)
{
	COLORREF color = RGB(255, 255, 255);
	Vec2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	Vec2 screen = { WINDOW_WIDTH, WINDOW_HEIGHT };

	// 라운드 시작 연출 중에는 어두운 판과 글씨를 연출이 직접 그리니까 여기서는 아무것도 쓰지 않는다
	if (m_state == BattleState::Intro)
		return;

	Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 70, 20 },
		std::format(L"Round {}    Time : {:.1f}", m_round, m_remainTime), color);

	if (m_state == BattleState::End)
	{
		Utils::DrawAlpha(hdc, center, screen, RGB(0, 0, 0), 180);
		Utils::DrawTextBox(hdc, center, screen, L"GameEnd", color);
	}
}

long long YKJScene::GetEnemyHp() const
{
	// 1라운드 체력에서 시작해서, 라운드가 하나 넘어갈 때마다 배율을 한 번씩 곱하고 반올림한다
	// 5 -> 6 -> 7 -> 9 -> 10 -> 12 -> 15 -> 18 -> 21 -> 26 ...
	double hp = (double)FIRST_ENEMY_HP * std::pow((double)ENEMY_HP_RATE, m_round - 1);
	return std::max(1LL, std::llround(hp));
}

void YKJScene::SpawnEnemie()
{
	// 이번 라운드 체력으로 나온다. 앞 라운드에 나와서 남아 있는 슬라임은 그때 체력 그대로다
	Slime* enemy = AddObject<Slime>(Layer::Enemy);
	enemy->SetPos(BattleArea::GetRandomPos());
	enemy->SetMaxHp(GetEnemyHp());
}
