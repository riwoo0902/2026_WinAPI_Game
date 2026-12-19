#include "pch.h"
#include "DemoTitleScene.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "SoundManager.h"
#include "EnemyManager.h"
#include "Background.h"
#include "BattleArea.h"
#include "Slime.h"
#include "SlimeDrop.h"
#include "AutoAttackRange.h"
#include "UIObject.h"
#include "Button.h"
#include "HoverButton.h"
#include "Renderer.h"
#include "IrisEffect.h"
#include "VolumeUI.h"

// 맵을 게임 씬보다 몇 배로 키워서 보여 줄지
const float ZOOM = 2.f;
// 키운 맵에서 화면 왼쪽 위 구석에 올 자리 (맵 좌표)
const float VIEW_LEFT = 300.f;
const float VIEW_TOP = 270.f;
// 화면에 보이는 맵의 크기 (맵 좌표)
const float VIEW_WIDTH = WINDOW_WIDTH / ZOOM;
const float VIEW_HEIGHT = WINDOW_HEIGHT / ZOOM;

// 왼쪽 판의 폭(화면의 45%)과 색, 불투명도(255가 완전히 덮음, 166이면 65%쯤)
const int PANEL_WIDTH = WINDOW_WIDTH * 45 / 100;
const COLORREF PANEL_COLOR = RGB(16, 20, 40);
const BYTE PANEL_ALPHA = 166;

// 공격 소리를 동시에 몇 겹까지 낼지
const int ATTACK_SOUND_COUNT = 3;

// 소리 조절 줄의 자리: 배경음악 줄과 효과음 줄의 y, 눈금 가운데와 -, + 버튼의 x
const float VOLUME_BGM_Y = 518.f;
const float VOLUME_SFX_Y = 554.f;
const float VOLUME_BAR_X = 224.f;
const float VOLUME_MINUS_X = 144.f;
const float VOLUME_PLUS_X = 304.f;
// -, + 버튼의 크기
const float VOLUME_BUTTON_SIZE = 28.f;

// 슬라임이 화면 끝이나 판에 바짝 붙지 않게 두는 여백 (맵 좌표)
const float AREA_MARGIN = 20.f;
// 처음 깔아 두는 수, 전체 최대 수
const int START_SLIME_COUNT = 5;
const int MAX_SLIME_COUNT = 10;
// 슬라임이 떨어지는 간격과 한 번에 떨어지는 수 (이 사이에서 무작위)
const float DROP_TIME = 2.f;
const int DROP_MIN_COUNT = 2;
const int DROP_MAX_COUNT = 3;
// 떨어지기 시작하는 높이가 화면 위쪽 끝에서 얼마나 더 위인지 (맵 좌표)
const float DROP_START_HEIGHT = 40.f;
// 타이틀에서는 한 대에 죽게 한다
const long long TITLE_SLIME_HP = 1;

void DemoTitleScene::Init()
{
	InitCamera();
	InitBackground();
	InitSlimes();
	InitAttackRange();
	InitPanel();
	InitGameTitleImage();
	InitStartButton();
	InitQuitButton();
	InitVolume();
	InitIris();
	InitSound();

	m_dropTimer = 0.f;
}

void DemoTitleScene::OnUpdate()
{
	// 화면이 다 닫혔으면 그때 전투 씬으로 넘어간다 (전투 씬은 같은 효과로 열리면서 시작한다)
	if (m_iris->IsClosed())
	{
		GET_SINGLE(SceneManager)->LoadScene(L"YKJ");
		return;
	}

	m_dropTimer += fDT;
	if (m_dropTimer >= DROP_TIME)
	{
		m_dropTimer = 0.f;
		DropSlimes();
	}
}

void DemoTitleScene::OnRelease()
{
	// 다른 씬에서는 슬라임이 다시 화면 전체를 다니도록 되돌려 놓는다
	BattleArea::ResetBounds();

	// 타이틀을 떠날 때 배경음악을 끈다
	GET_SINGLE(SoundManager)->StopBGM();
}

void DemoTitleScene::InitCamera()
{
	// 씬에 있는 카메라 값으로 슬라임, 범위 원 같은 것들을 ZOOM배로 키워서 그린다
	cameraZoom = { ZOOM, ZOOM };
	cameraPos = { VIEW_LEFT * ZOOM, VIEW_TOP * ZOOM };

	// 슬라임이 다닐 수 있는 곳은 화면에서 왼쪽 판을 뺀 오른쪽 부분 (맵 좌표로 바꿔서 정한다)
	RECT bounds = {};
	bounds.left = (LONG)(VIEW_LEFT + PANEL_WIDTH / ZOOM + AREA_MARGIN);
	bounds.top = (LONG)(VIEW_TOP + AREA_MARGIN);
	bounds.right = (LONG)(VIEW_LEFT + VIEW_WIDTH - AREA_MARGIN);
	bounds.bottom = (LONG)(VIEW_TOP + VIEW_HEIGHT - AREA_MARGIN);
	BattleArea::SetBounds(bounds);
}

void DemoTitleScene::InitBackground()
{
	// 배경은 카메라 영향을 받지 않는 오브젝트라서, 직접 ZOOM배 크기로 만들고
	// 보여 줄 자리가 화면 왼쪽 위에 오도록 그만큼 왼쪽 위로 밀어서 놓는다
	Background* bg = AddObject<Background>(Layer::BackGround);
	bg->SetSize({ WINDOW_WIDTH * ZOOM, WINDOW_HEIGHT * ZOOM });
	bg->SetPos({ WINDOW_WIDTH * ZOOM / 2.f - VIEW_LEFT * ZOOM, WINDOW_HEIGHT * ZOOM / 2.f - VIEW_TOP * ZOOM });
	bg->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"BattleBackGround"));
}

void DemoTitleScene::InitSlimes()
{
	for (int i = 0; i < START_SLIME_COUNT; ++i)
	{
		Slime* slime = AddObject<Slime>(Layer::Enemy);
		slime->SetPos(BattleArea::GetRandomPos());
		slime->SetReward(false);   // 타이틀에서 잡힌 슬라임은 골드와 처치 수를 올리지 않는다
		slime->SetMaxHp(TITLE_SLIME_HP);
	}
}

void DemoTitleScene::InitAttackRange()
{
	// 슬라임(Enemy)보다 뒤, 판과 버튼(UI)보다 앞에 그려지는 층
	// 오른쪽 영역의 한가운데에서 시작한다
	AutoAttackRange* range = AddObject<AutoAttackRange>(Layer::Player);
	range->SetPos({ VIEW_LEFT + (PANEL_WIDTH / ZOOM + VIEW_WIDTH) / 2.f, VIEW_TOP + VIEW_HEIGHT / 2.f });
}

void DemoTitleScene::InitPanel()
{
	// 화면 왼쪽을 덮는 어두운 반투명 판
	Background* panel = AddObject<Background>(Layer::UI);
	panel->SetSize({ PANEL_WIDTH, WINDOW_HEIGHT });
	panel->SetPos({ PANEL_WIDTH / 2, WINDOW_HEIGHT / 2 });
	panel->SetColor(PANEL_COLOR);
	panel->SetAlpha(PANEL_ALPHA);
}

void DemoTitleScene::InitGameTitleImage()
{
	UIObject* gameTitle = AddObject<UIObject>(Layer::UI);
	gameTitle->SetSize({ 436, 248 });
	gameTitle->SetPos({ PANEL_WIDTH / 2, 185 });

	Renderer* titleRender = gameTitle->AddComponent<Renderer>();
	titleRender->SetTexture(GET_SINGLE(ResourceManager)->GetTexture(L"TitleLogo"));
}

void DemoTitleScene::InitStartButton()
{
	UIObject* startBtn = AddObject<UIObject>(Layer::UI);
	startBtn->SetSize({ 240, 48 });
	startBtn->SetPos({ 200, 392 });

	// 버튼은 눌렸을 때 실행할 함수를 등록받는 방식이라, GameStart를 부르는 함수를 만들어 넘긴다
	Button* btn = startBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { GameStart(); });

	Texture* normalTex = GET_SINGLE(ResourceManager)->GetTexture(L"SignStartNormal");
	Texture* hoverTex = GET_SINGLE(ResourceManager)->GetTexture(L"SignStartHover");

	Renderer* btnRender = startBtn->AddComponent<Renderer>();
	btnRender->SetTexture(normalTex);

	HoverButton* hover = startBtn->AddComponent<HoverButton>();
	hover->SetTextures(normalTex, hoverTex);
}

void DemoTitleScene::InitQuitButton()
{
	UIObject* quitBtn = AddObject<UIObject>(Layer::UI);
	quitBtn->SetSize({ 240, 48 });
	quitBtn->SetPos({ 200, 456 });

	Button* btn = quitBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([this](ButtonEvt evt) { GameQuit(); });

	Texture* normalTex = GET_SINGLE(ResourceManager)->GetTexture(L"SignQuitNormal");
	Texture* hoverTex = GET_SINGLE(ResourceManager)->GetTexture(L"SignQuitHover");

	Renderer* btnRender = quitBtn->AddComponent<Renderer>();
	btnRender->SetTexture(normalTex);

	HoverButton* hover = quitBtn->AddComponent<HoverButton>();
	hover->SetTextures(normalTex, hoverTex);
}

void DemoTitleScene::InitVolume()
{
	AddVolumeRow(VolumeType::BGM, VOLUME_BGM_Y);
	AddVolumeRow(VolumeType::SFX, VOLUME_SFX_Y);
}

void DemoTitleScene::AddVolumeRow(VolumeType type, float y)
{
	// 이름과 눈금을 그리는 오브젝트
	VolumeUI* volume = AddObject<VolumeUI>(Layer::UI);
	volume->SetPos({ VOLUME_BAR_X, y });
	volume->SetType(type);

	// 눈금 양옆에 내리는 버튼(-1)과 올리는 버튼(+1)을 붙인다
	AddVolumeButton(volume, -1, VOLUME_MINUS_X, y);
	AddVolumeButton(volume, +1, VOLUME_PLUS_X, y);
}

void DemoTitleScene::AddVolumeButton(VolumeUI* volume, int delta, float x, float y)
{
	UIObject* volumeBtn = AddObject<UIObject>(Layer::UI);
	volumeBtn->SetSize({ VOLUME_BUTTON_SIZE, VOLUME_BUTTON_SIZE });
	volumeBtn->SetPos({ x, y });

	// 눌리면 어느 줄(volume)을 얼마나(delta) 바꿀지 기억해 뒀다가 Change를 부른다
	Button* btn = volumeBtn->AddComponent<Button>();
	btn->OnEvent.Subscribe([volume, delta](ButtonEvt evt) { volume->Change(delta); });

	// delta가 음수면 - 그림, 양수면 + 그림을 쓴다
	Texture* normalTex = nullptr;
	Texture* hoverTex = nullptr;
	if (delta < 0)
	{
		normalTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumeMinusNormal");
		hoverTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumeMinusHover");
	}
	else
	{
		normalTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumePlusNormal");
		hoverTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumePlusHover");
	}

	Renderer* btnRender = volumeBtn->AddComponent<Renderer>();
	btnRender->SetTexture(normalTex);

	HoverButton* hover = volumeBtn->AddComponent<HoverButton>();
	hover->SetTextures(normalTex, hoverTex);
}

void DemoTitleScene::InitIris()
{
	// 판, 로고, 버튼까지 전부 가려야 해서 같은 층에서 순서(ZOrder)를 가장 높게 준다
	m_iris = AddObject<IrisEffect>(Layer::UI);
	m_iris->SetZOrder(100);
	m_iris->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });   // 화면 한가운데로 모이며 닫힌다
}

void DemoTitleScene::InitSound()
{
	// 자동 공격할 때 나는 소리를 "TitleAttack"이라는 이름으로 등록한다
	// 이미 등록된 이름이면 Load가 그냥 넘어가서, 타이틀로 다시 돌아와도 문제없다
	GET_SINGLE(SoundManager)->Load("TitleAttack", L"Sound\\title_attack.wav", false, ATTACK_SOUND_COUNT);

	// 배경음악은 등록 없이 파일 경로로 바로 틀고, 끝나면 알아서 처음부터 다시 나온다
	// 소리 크기는 소리 조절 줄(VolumeUI)에 저장된 단계대로 맞춘다
	VolumeUI::Apply(VolumeType::BGM);
	VolumeUI::Apply(VolumeType::SFX);
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\title_bgm.ogg");
}

void DemoTitleScene::DropSlimes()
{
	int count = DROP_MIN_COUNT + rand() % (DROP_MAX_COUNT - DROP_MIN_COUNT + 1);
	for (int i = 0; i < count; ++i)
	{
		// 땅에 있는 수와 떨어지는 중인 수를 합쳐서 최대 수를 넘지 않게 한다
		int slimeCount = (int)GET_SINGLE(EnemyManager)->GetEnemies().size() + SlimeDrop::GetCount();
		if (slimeCount >= MAX_SLIME_COUNT)
			return;

		// 판과 로고보다 뒤에 그려지도록 같은 층에서 순서(ZOrder)를 더 낮게 준다
		SlimeDrop* drop = AddObject<SlimeDrop>(Layer::UI);
		drop->SetZOrder(-1);
		drop->Drop(BattleArea::GetRandomPos(), VIEW_TOP - DROP_START_HEIGHT);
	}
}

void DemoTitleScene::GameStart()
{
	// 바로 넘어가지 않고 화면부터 닫는다. 씬 전환은 다 닫힌 뒤 OnUpdate에서 한다
	m_iris->Close();
}

void DemoTitleScene::GameQuit()
{
	// 윈도우에 종료 메시지를 보낸다. 메시지 루프가 이걸 받으면 프로그램이 끝난다
	::PostQuitMessage(0);
}
