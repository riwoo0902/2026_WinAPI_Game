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

constexpr float ROUND_TIME = 30.f;
constexpr int MAX_ENEMY = 30;           // 화면에 동시에 있을 수 있는 슬라임 수
const float END_WAIT_TIME = 2.f;        // GameEnd를 보여 준 뒤 메뉴로 넘어가기까지의 시간
const float BGM_VOLUME = 0.5f;          // 배경음악 크기 (0 ~ 1), 타이틀과 같은 크기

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
	m_intro->Play(m_round);

	m_spawnTimer = 0.f;
	m_spawnCount = 0;
	m_remainTime = ROUND_TIME;
	m_state = BattleState::Intro;
	m_stateTimer = 0.f;

	// 전투 배경음악. 끝나면 알아서 처음부터 다시 나온다
	GET_SINGLE(SoundManager)->SetBGMVolume(BGM_VOLUME);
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
		GET_SINGLE(StatManager)->Add(StatType::Range, 8.f);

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

	m_remainTime -= fDT;
	if (m_remainTime <= 0.f)
	{
		m_remainTime = 0.f;
		m_state = BattleState::End;
		m_stateTimer = 0.f;
		m_range->SetActive(false);
		return;
	}

	// 잡혀서 자리가 비면 0.3초마다 하나씩 다시 채운다
	constexpr float SPAWN_TIME = 0.3f;

	m_spawnTimer += fDT;
	if (m_spawnTimer >= SPAWN_TIME)
	{
		m_spawnTimer -= SPAWN_TIME;
		if ((int)GET_SINGLE(EnemyManager)->GetEnemies().size() < MAX_ENEMY)
			SpawnEnemie();
	}
}

void YKJScene::IntroUpdate()
{
	// 화면이 멀어지기 시작할 때(연출 시작 0.3초 뒤)부터, 어두운 동안 슬라임이 따다닥 나온다
	const float SPAWN_START_TIME = 0.3f;
	const float BURST_SPAWN_TIME = 0.05f;   // 따다닥 나오는 간격

	if (m_stateTimer >= SPAWN_START_TIME && m_spawnCount < MAX_ENEMY)
	{
		m_spawnTimer += fDT;
		while (m_spawnTimer >= BURST_SPAWN_TIME && m_spawnCount < MAX_ENEMY)
		{
			m_spawnTimer -= BURST_SPAWN_TIME;
			SpawnEnemie();
			++m_spawnCount;
		}
	}

	// 연출이 끝나서 화면이 밝아지면 그때부터 공격할 수 있고 시간이 흐른다
	if (!m_intro->IsPlaying())
	{
		m_state = BattleState::Play;
		m_stateTimer = 0.f;
		m_spawnTimer = 0.f;
		m_range->SetActive(true);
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

	Utils::DrawTextColor(hdc, { WINDOW_WIDTH / 2 - 30, 20 },
		std::format(L"Time : {:.1f}", m_remainTime), color);

	if (m_state == BattleState::End)
	{
		Utils::DrawAlpha(hdc, center, screen, RGB(0, 0, 0), 180);
		Utils::DrawTextBox(hdc, center, screen, L"GameEnd", color);
	}
}

void YKJScene::SpawnEnemie()
{
	Object* enemy = AddObject<Slime>(Layer::Enemy);
	enemy->SetPos(BattleArea::GetRandomPos());
}
