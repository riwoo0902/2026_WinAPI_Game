#include "pch.h"
#include "NodeInits.h"
#include "Scene.h"
#include "TechTreeNode.h"
#include "Button.h"
#include "Renderer.h"
#include "ResourceManager.h"
#include "TextComponent.h"
#include "LineObject.h"
#include "TreeLine.h"
#include "StatManager.h"
#include "WeaponManager.h"
#include "SwordWeapon.h"
#include "LightningWeapon.h"
#include "GasWeapon.h"
#include "TurretWeapon.h"

// 테크트리 툴에서 "시작" 노드가 놓인 자리. 툴 좌표에서 이 값을 빼고 화면 가운데에 더한다
const Vector2 TOOL_CENTER = { 600, 350 };
// 툴에서 잡은 칸 사이 거리를 화면에서는 이 배율로 줄여서 놓는다 (칸이 100에서 40으로 작아진 만큼)
const float TREE_SCALE = 0.4f;

vector<TechTreeNode*> NodeInits::InitTechTreeNodes(Scene* scene)
{
	Vector2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };
	auto toolPos = [center](float x, float y) { return center + (Vector2{ x, y } - TOOL_CENTER) * TREE_SCALE; };
	auto addStat = [](StatType type, float value)
		{
			return [type, value]() { GET_SINGLE(StatManager)->Add(type, value); };
		};
	auto* wm = GET_SINGLE(WeaponManager);

	//노드 생성은 claude로 애디터를 만들고 json으로 데이터화 한 다음 코드 잘 만들어 달라고 했다.

	// key는 업그레이드 기록에 쓰이니 한 번 정하면 바꾸지 않는다
	TechTreeNode* start = CreateNode(scene, L"Start", toolPos(600, 350), L"시작", 1, []() {});

	// 공격력
	TechTreeNode* attackUp = CreateNode(scene, L"AttackUp", toolPos(800, 425), L"공격력 +1", 20,
		addStat(StatType::Damage, 1.f));
	TechTreeNode* attackUp2 = CreateNode(scene, L"Test4", toolPos(975, 425), L"공격력 +2", 30,
		addStat(StatType::Damage, 2.f));

	// 범위
	TechTreeNode* rangeUp = CreateNode(scene, L"RangeUp", toolPos(800, 275), L"범위 +0.2", 20,
		addStat(StatType::Range, 0.2f));
	TechTreeNode* rangeUp2 = CreateNode(scene, L"Node7", toolPos(975, 275), L"범위 +0.3", 30,
		addStat(StatType::Range, 0.3f));

	// 공격 속도
	TechTreeNode* speedUp = CreateNode(scene, L"Node8", toolPos(800, 575), L"공격속도 +0.2", 20,
		addStat(StatType::AttackSpeed, 0.2f));
	TechTreeNode* speedUp2 = CreateNode(scene, L"Test5", toolPos(975, 575), L"공격 속도 +0.3", 30,
		addStat(StatType::AttackSpeed, 0.3f));

	// 공격력, 범위, 공격 속도 2단계를 다 찍어야 열린다
	TechTreeNode* goldUp = CreateNode(scene, L"Node9", toolPos(1150, 425), L"골드 획득량 + 10%", 100,
		addStat(StatType::GoldGain, 0.1f));

	// 라운드
	TechTreeNode* roundTimeUp = CreateNode(scene, L"Node10", toolPos(800, 125), L"라운드 시간 +1", 20,
		addStat(StatType::RoundTime, 1.f));
	TechTreeNode* startSlimeUp = CreateNode(scene, L"Node11", toolPos(975, 125), L"시작 슬라임 + 10", 50,
		addStat(StatType::StartSlimeCount, 10.f));
	TechTreeNode* spawnSpeedUp = CreateNode(scene, L"Node12", toolPos(1150, 125), L"슬라임 생성 속도 +1", 70,
		addStat(StatType::SlimeSpawnSpeed, 1.f));

	// 무기 해금 (골드 획득량 노드 뒤에 네 갈래)
	TechTreeNode* goldUp2 = CreateNode(scene, L"Node13", toolPos(355, 352), L"골드 획득량 + 10%", 150,
		addStat(StatType::GoldGain, 0.1f));
	TechTreeNode* lightningUnlock = CreateNode(scene, L"Node14", toolPos(350, 125), L"번개 해금", 500,
		[wm]() { wm->lightning->canUse = true; });
	TechTreeNode* swordUnlock = CreateNode(scene, L"Node15", toolPos(175, 350), L"검 해금", 500,
		[wm]() { wm->sword->canUse = true; });
	TechTreeNode* gasUnlock = CreateNode(scene, L"Node16", toolPos(250, 550), L"독가스 해금", 500,
		[wm]() { wm->gas->canUse = true; });
	TechTreeNode* turretUnlock = CreateNode(scene, L"Node17", toolPos(451, 555), L"터렛 해금", 500,
		[wm]() { wm->turret->canUse = true; });

	// 독가스 (독가스 해금 뒤에 네 갈래, 마지막에 하나로 모인다)
	TechTreeNode* gasSizeUp = CreateNode(scene, L"Node18", toolPos(175, 775), L"독가스 크기 +50%", 250,
		[wm]() { wm->gas->radius *= 1.5f; });
	TechTreeNode* gasSizeUp2 = CreateNode(scene, L"Node24", toolPos(175, 1100), L"독가스 크기 +50%", 500,
		[wm]() { wm->gas->radius *= 1.5f; });

	TechTreeNode* gasDurationUp = CreateNode(scene, L"Node19", toolPos(375, 775), L"독가스 지속시간 +2", 250,
		[wm]() { wm->gas->gasDuration += 2.f; });
	TechTreeNode* gasDurationUp2 = CreateNode(scene, L"Node25", toolPos(375, 1100), L"독가스 지속시간 + 3", 750,
		[wm]() { wm->gas->gasDuration += 3.f; });

	// 첫 단계에서 둔화를 켜고 10%로 시작한다
	TechTreeNode* gasSlowUp = CreateNode(scene, L"Node20", toolPos(575, 775), L"독가스 둔화 + 10%", 250,
		[wm]() { wm->gas->isPoolSlow = true; wm->gas->poolSlowRate = 0.1f; });
	TechTreeNode* gasSlowUp2 = CreateNode(scene, L"Node21", toolPos(575, 950), L"독가스 둔화 + 20%", 500,
		[wm]() { wm->gas->poolSlowRate += 0.2f; });
	TechTreeNode* gasSlowUp3 = CreateNode(scene, L"Node22", toolPos(575, 1100), L"독가스 둔화 + 20%", 750,
		[wm]() { wm->gas->poolSlowRate += 0.2f; });

	TechTreeNode* gasTickUp = CreateNode(scene, L"Node23", toolPos(0, 775), L"독 데미지 간격 -0.1", 500,
		[wm]() { wm->gas->tickDelay -= 0.1f; });
	TechTreeNode* gasTickUp2 = CreateNode(scene, L"Node27", toolPos(0, 1100), L"독 데미지 간격 -0.2", 1000,
		[wm]() { wm->gas->tickDelay -= 0.2f; });

	// 네 갈래 마지막 노드를 다 찍어야 열린다
	TechTreeNode* gasDeathPool = CreateNode(scene, L"Node26", toolPos(275, 1300), L"적 처치시 독가스 생성", 3000,
		[wm]() { wm->gas->isDeathPool = true; });

	// 테스트용 : 그 무기의 능력을 전부 켜고 전용 스탯을 크게 올린다
	TechTreeNode* swordTest = CreateNode(scene, L"Node28", toolPos(-150, 350), L"검 테스트", 1,
		[wm]()
		{
			SwordWeapon* sword = wm->sword;
			sword->Damage += 10.f;
			sword->radius *= 2.5f;
			sword->attackSpeed *= 3.f;

			sword->isAdditionalAttack = true;
			sword->AdditionalAttack += 3;

			sword->isExtraSpin = true;
			sword->extraSpinChance = 0.8f;
		});
	TechTreeNode* lightningTest = CreateNode(scene, L"Node29", toolPos(350, -100), L"번개 테스트", 1,
		[wm]()
		{
			LightningWeapon* lightning = wm->lightning;
			lightning->Damage += 10.f;
			lightning->radius *= 2.f;
			lightning->attackSpeed *= 3.f;

			lightning->isChain = true;
			lightning->chainCount += 6;
			lightning->chainBoltCount += 3;
			lightning->chainRange += 130.f;

			lightning->isAutoStrike = true;
			lightning->autoStrikeDelay = 3;

			lightning->isStackDamage = true;
			lightning->stackDamagePerHit = 0.5f;
			lightning->maxStackDamage = 50.f;
		});
	TechTreeNode* turretTest = CreateNode(scene, L"Node30", toolPos(750, 775), L"터렛 테스트", 0,
		[wm]()
		{
			TurretWeapon* turret = wm->turret;
			turret->Damage += 10.f;
			turret->radius *= 2.5f;
			turret->attackSpeed *= 2.f;
			turret->turretAttackSpeed = 5.f;
			turret->turretDuration = 10.f;

			turret->isGun = true;	// 켜면 지뢰 대신 총을 쏜다
			turret->bulletSpeed = 800.f;
		});

	// 검 트리 (검 해금 뒤에 네 갈래, 마지막에 하나로 모인다)
	TechTreeNode* swordDamageUp = CreateNode(scene, L"Node31", toolPos(-150, 25), L"검 공격력 +1", 250,
		[wm]() { wm->sword->Damage += 1.f; });
	TechTreeNode* swordDamageUp2 = CreateNode(scene, L"Node32", toolPos(-350, 25), L"검 공격력 +2", 500,
		[wm]() { wm->sword->Damage += 2.f; });
	TechTreeNode* swordRangeUp = CreateNode(scene, L"Node33", toolPos(-150, 175), L"검 범위 +25%", 250,
		[wm]() { wm->sword->radius *= 1.25f; });
	TechTreeNode* swordRangeUp2 = CreateNode(scene, L"Node34", toolPos(-350, 175), L"검 범위 +25%", 500,
		[wm]() { wm->sword->radius *= 1.25f; });
	TechTreeNode* swordSpeedUp = CreateNode(scene, L"Node35", toolPos(-150, 525), L"검 공격 속도 +20%", 250,
		[wm]() { wm->sword->attackSpeed *= 1.2f; });
	TechTreeNode* swordSpeedUp2 = CreateNode(scene, L"Node36", toolPos(-350, 525), L"검 공격 속도 +30%", 500,
		[wm]() { wm->sword->attackSpeed *= 1.3f; });
	TechTreeNode* swordExtraSpin = CreateNode(scene, L"Node37", toolPos(-150, 675), L"추가 회전 20%", 500,
		[wm]() { wm->sword->isExtraSpin = true; });
	TechTreeNode* swordExtraSpin2 = CreateNode(scene, L"Node38", toolPos(-350, 675), L"추가 회전 확률 +20%", 750,
		[wm]() { wm->sword->extraSpinChance += 0.2f; });
	TechTreeNode* swordExtraSpin3 = CreateNode(scene, L"Node39", toolPos(-550, 675), L"추가 회전 확률 +20%", 1000,
		[wm]() { wm->sword->extraSpinChance += 0.2f; });
	// 네 갈래 마지막 노드를 다 찍어야 열린다
	TechTreeNode* swordAdditional = CreateNode(scene, L"Node40", toolPos(-750, 350), L"다른 적에게도 회전", 3000,
		[wm]() { wm->sword->isAdditionalAttack = true; wm->sword->AdditionalAttack += 1; });

	// 번개 트리 (번개 해금 뒤에 네 갈래, 마지막에 하나로 모인다)
	TechTreeNode* lightningDamageUp = CreateNode(scene, L"Node41", toolPos(0, -100), L"번개 공격력 +2", 250,
		[wm]() { wm->lightning->Damage += 2.f; });
	TechTreeNode* lightningDamageUp2 = CreateNode(scene, L"Node42", toolPos(0, -275), L"번개 공격력 +3", 500,
		[wm]() { wm->lightning->Damage += 3.f; });
	TechTreeNode* lightningRangeUp = CreateNode(scene, L"Node43", toolPos(175, -100), L"번개 범위 +25%", 250,
		[wm]() { wm->lightning->radius *= 1.25f; });
	TechTreeNode* lightningRangeUp2 = CreateNode(scene, L"Node44", toolPos(175, -275), L"번개 범위 +25%", 500,
		[wm]() { wm->lightning->radius *= 1.25f; });
	TechTreeNode* lightningChain = CreateNode(scene, L"Node45", toolPos(525, -100), L"연쇄 번개", 500,
		[wm]() { wm->lightning->isChain = true; });
	TechTreeNode* lightningChain2 = CreateNode(scene, L"Node46", toolPos(525, -275), L"연쇄 횟수 +2", 750,
		[wm]() { wm->lightning->chainCount += 2; });
	TechTreeNode* lightningChain3 = CreateNode(scene, L"Node47", toolPos(525, -450), L"연쇄 줄기 +1", 1000,
		[wm]() { wm->lightning->chainBoltCount += 1; });
	TechTreeNode* lightningStack = CreateNode(scene, L"Node48", toolPos(700, -100), L"적중 시 데미지 누적", 500,
		[wm]() { wm->lightning->isStackDamage = true; });
	TechTreeNode* lightningStack2 = CreateNode(scene, L"Node49", toolPos(700, -275), L"누적 데미지 +0.1", 750,
		[wm]() { wm->lightning->stackDamagePerHit += 0.1f; });
	// 네 갈래 마지막 노드를 다 찍어야 열린다
	TechTreeNode* lightningAutoStrike = CreateNode(scene, L"Node50", toolPos(350, -650), L"자동 번개", 3000,
		[wm]() { wm->lightning->isAutoStrike = true; });

	// 터렛 트리 (터렛 해금 뒤에 네 갈래, 마지막에 하나로 모인다)
	TechTreeNode* turretDamageUp = CreateNode(scene, L"Node51", toolPos(950, 775), L"터렛 공격력 +1", 250,
		[wm]() { wm->turret->Damage += 1.f; });
	TechTreeNode* turretDamageUp2 = CreateNode(scene, L"Node52", toolPos(950, 950), L"터렛 공격력 +2", 500,
		[wm]() { wm->turret->Damage += 2.f; });
	TechTreeNode* turretMineUp = CreateNode(scene, L"Node53", toolPos(1125, 775), L"지뢰 폭발 범위 +50%", 250,
		[wm]() { wm->turret->mineExplodeRadius *= 1.5f; });
	TechTreeNode* turretMineUp2 = CreateNode(scene, L"Node54", toolPos(1125, 950), L"지뢰 폭발 범위 +50%", 500,
		[wm]() { wm->turret->mineExplodeRadius *= 1.5f; });
	TechTreeNode* turretDurationUp = CreateNode(scene, L"Node55", toolPos(1300, 775), L"터렛 유지시간 +2", 250,
		[wm]() { wm->turret->turretDuration += 2.f; });
	TechTreeNode* turretDurationUp2 = CreateNode(scene, L"Node56", toolPos(1300, 950), L"터렛 유지시간 +3", 750,
		[wm]() { wm->turret->turretDuration += 3.f; });
	TechTreeNode* turretSpeedUp = CreateNode(scene, L"Node57", toolPos(1475, 775), L"터렛 공격 속도 +0.5", 500,
		[wm]() { wm->turret->turretAttackSpeed += 0.5f; });
	TechTreeNode* turretSpeedUp2 = CreateNode(scene, L"Node58", toolPos(1475, 950), L"터렛 공격 속도 +0.5", 750,
		[wm]() { wm->turret->turretAttackSpeed += 0.5f; });
	// 네 갈래 마지막 노드를 다 찍어야 열린다
	TechTreeNode* turretGun = CreateNode(scene, L"Node59", toolPos(1200, 1150), L"총 쏘는 터렛", 3000,
		[wm]() { wm->turret->isGun = true; });

	Connect(scene, start, attackUp);
	Connect(scene, attackUp, attackUp2);
	Connect(scene, start, rangeUp);
	Connect(scene, rangeUp, rangeUp2);
	Connect(scene, start, speedUp);
	Connect(scene, speedUp, speedUp2);
	Connect(scene, rangeUp2, goldUp);
	Connect(scene, attackUp2, goldUp);
	Connect(scene, speedUp2, goldUp);
	Connect(scene, start, roundTimeUp);
	Connect(scene, roundTimeUp, startSlimeUp);
	Connect(scene, startSlimeUp, spawnSpeedUp);
	Connect(scene, start, goldUp2);
	Connect(scene, goldUp2, lightningUnlock);
	Connect(scene, goldUp2, swordUnlock);
	Connect(scene, goldUp2, gasUnlock);
	Connect(scene, goldUp2, turretUnlock);
	Connect(scene, gasUnlock, gasSizeUp);
	Connect(scene, gasSizeUp, gasSizeUp2);
	Connect(scene, gasUnlock, gasDurationUp);
	Connect(scene, gasDurationUp, gasDurationUp2);
	Connect(scene, gasUnlock, gasSlowUp);
	Connect(scene, gasSlowUp, gasSlowUp2);
	Connect(scene, gasSlowUp2, gasSlowUp3);
	Connect(scene, gasUnlock, gasTickUp);
	Connect(scene, gasTickUp, gasTickUp2);
	Connect(scene, gasDurationUp2, gasDeathPool);
	Connect(scene, gasSizeUp2, gasDeathPool);
	Connect(scene, gasSlowUp3, gasDeathPool);
	Connect(scene, gasTickUp2, gasDeathPool);
	Connect(scene, swordUnlock, swordTest);
	Connect(scene, lightningUnlock, lightningTest);
	Connect(scene, turretUnlock, turretTest);
	Connect(scene, swordUnlock, swordDamageUp);
	Connect(scene, swordDamageUp, swordDamageUp2);
	Connect(scene, swordUnlock, swordRangeUp);
	Connect(scene, swordRangeUp, swordRangeUp2);
	Connect(scene, swordUnlock, swordSpeedUp);
	Connect(scene, swordSpeedUp, swordSpeedUp2);
	Connect(scene, swordUnlock, swordExtraSpin);
	Connect(scene, swordExtraSpin, swordExtraSpin2);
	Connect(scene, swordExtraSpin2, swordExtraSpin3);
	Connect(scene, swordDamageUp2, swordAdditional);
	Connect(scene, swordRangeUp2, swordAdditional);
	Connect(scene, swordSpeedUp2, swordAdditional);
	Connect(scene, swordExtraSpin3, swordAdditional);
	Connect(scene, lightningUnlock, lightningDamageUp);
	Connect(scene, lightningDamageUp, lightningDamageUp2);
	Connect(scene, lightningUnlock, lightningRangeUp);
	Connect(scene, lightningRangeUp, lightningRangeUp2);
	Connect(scene, lightningUnlock, lightningChain);
	Connect(scene, lightningChain, lightningChain2);
	Connect(scene, lightningChain2, lightningChain3);
	Connect(scene, lightningUnlock, lightningStack);
	Connect(scene, lightningStack, lightningStack2);
	Connect(scene, lightningDamageUp2, lightningAutoStrike);
	Connect(scene, lightningRangeUp2, lightningAutoStrike);
	Connect(scene, lightningChain3, lightningAutoStrike);
	Connect(scene, lightningStack2, lightningAutoStrike);
	Connect(scene, turretUnlock, turretDamageUp);
	Connect(scene, turretDamageUp, turretDamageUp2);
	Connect(scene, turretUnlock, turretMineUp);
	Connect(scene, turretMineUp, turretMineUp2);
	Connect(scene, turretUnlock, turretDurationUp);
	Connect(scene, turretDurationUp, turretDurationUp2);
	Connect(scene, turretUnlock, turretSpeedUp);
	Connect(scene, turretSpeedUp, turretSpeedUp2);
	Connect(scene, turretDamageUp2, turretGun);
	Connect(scene, turretMineUp2, turretGun);
	Connect(scene, turretDurationUp2, turretGun);
	Connect(scene, turretSpeedUp2, turretGun);

	// 칸마다 가운데에 그릴 아이콘을 정한다 (무기 해금 칸은 아래쪽 무기 칸과 같은 그림, 골드 칸은 골드 아이콘을 쓴다)
	auto* rm = GET_SINGLE(ResourceManager);
	start->SetTexture(rm->GetTexture(L"IconStart"));
	attackUp->SetTexture(rm->GetTexture(L"IconAttack"));
	attackUp2->SetTexture(rm->GetTexture(L"IconAttack"));
	rangeUp->SetTexture(rm->GetTexture(L"IconRange"));
	rangeUp2->SetTexture(rm->GetTexture(L"IconRange"));
	speedUp->SetTexture(rm->GetTexture(L"IconSpeed"));
	speedUp2->SetTexture(rm->GetTexture(L"IconSpeed"));
	goldUp->SetTexture(rm->GetTexture(L"GoldIcon"));
	roundTimeUp->SetTexture(rm->GetTexture(L"IconTime"));
	startSlimeUp->SetTexture(rm->GetTexture(L"IconSlime"));
	spawnSpeedUp->SetTexture(rm->GetTexture(L"IconSpawn"));
	goldUp2->SetTexture(rm->GetTexture(L"GoldIcon"));
	lightningUnlock->SetTexture(rm->GetTexture(L"IconWeaponLightning"));
	swordUnlock->SetTexture(rm->GetTexture(L"IconWeaponSword"));
	gasUnlock->SetTexture(rm->GetTexture(L"IconWeaponGas"));
	turretUnlock->SetTexture(rm->GetTexture(L"IconWeaponTurret"));
	gasSizeUp->SetTexture(rm->GetTexture(L"IconGasSize"));
	gasSizeUp2->SetTexture(rm->GetTexture(L"IconGasSize"));
	gasDurationUp->SetTexture(rm->GetTexture(L"IconGasTime"));
	gasDurationUp2->SetTexture(rm->GetTexture(L"IconGasTime"));
	gasSlowUp->SetTexture(rm->GetTexture(L"IconGasSlow"));
	gasSlowUp2->SetTexture(rm->GetTexture(L"IconGasSlow"));
	gasSlowUp3->SetTexture(rm->GetTexture(L"IconGasSlow"));
	gasTickUp->SetTexture(rm->GetTexture(L"IconGasTick"));
	gasTickUp2->SetTexture(rm->GetTexture(L"IconGasTick"));
	gasDeathPool->SetTexture(rm->GetTexture(L"IconGasPool"));

	vector<TechTreeNode*> nodes = {
		start, attackUp, attackUp2, rangeUp, rangeUp2, speedUp, speedUp2, goldUp,
		roundTimeUp, startSlimeUp, spawnSpeedUp,
		goldUp2, lightningUnlock, swordUnlock, gasUnlock, turretUnlock,
		gasSizeUp, gasSizeUp2, gasDurationUp, gasDurationUp2, gasSlowUp, gasSlowUp2, gasSlowUp3,
		gasTickUp, gasTickUp2, gasDeathPool,
		swordTest, lightningTest, turretTest,
		swordDamageUp, swordDamageUp2, swordRangeUp, swordRangeUp2, swordSpeedUp, swordSpeedUp2, swordExtraSpin, swordExtraSpin2, swordExtraSpin3, swordAdditional,
		lightningDamageUp, lightningDamageUp2, lightningRangeUp, lightningRangeUp2, lightningChain, lightningChain2, lightningChain3, lightningStack, lightningStack2, lightningAutoStrike,
		turretDamageUp, turretDamageUp2, turretMineUp, turretMineUp2, turretDurationUp, turretDurationUp2, turretSpeedUp, turretSpeedUp2, turretGun };

	// 이전 노드를 다 업그레이드한 노드만 보이게 한다
	for (TechTreeNode* n : nodes)
		n->RefreshVisible();

	return nodes;
}

TechTreeNode* NodeInits::CreateNode(Scene* scene, const wstring& key, Vector2 pos, wstring data, long long goldCost, std::function<void()> upgradeEvt)
{
	TechTreeNode* node = scene->AddObject<TechTreeNode>(Layer::Default);

	node->SetPos(pos); // 위치 설정
	node->SetKey(key); // 업그래이드 여부를 확인하기 위한 키(set에 키가 있으면 업그래이드 한거)
	node->SetData(data); // 텍스트 설정
	node->SetCost(CurrencyType::Gold, goldCost); // 가격 설정
	node->SetUpgradeEvt(upgradeEvt); // 업그래이드하면 실행되는 함수

	return node;
}

void NodeInits::Connect(Scene* scene, TechTreeNode* prev, TechTreeNode* next)
{
	// 가로와 세로로만 꺾이는 연결선. 양쪽 칸을 알려 주면 선이 스스로 길과 색을 정한다
	TreeLine* line = scene->AddObject<TreeLine>(Layer::Default);
	line->SetNodes(prev, next);
	next->AddPrevNode(prev, line);
}

LineObject* NodeInits::CreateLine(Scene* scene, Object* start, Object* end)
{
	LineObject* line = scene->AddObject<LineObject>(Layer::Default);
	line->SetZOrder(-1);
	line->SetLine(start->GetPos(), end->GetPos());
	HPEN pen = GET_SINGLE(ResourceManager)->GetPen(PenType::TreeLine);
	line->SetPen(pen);
	return line;
}
