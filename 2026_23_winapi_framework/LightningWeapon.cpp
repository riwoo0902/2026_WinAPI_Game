#include "pch.h"
#include "LightningWeapon.h"
#include "Object.h"
#include "EnemyManager.h"
#include "Health.h"
#include "SceneManager.h"
#include "Scene.h"
#include "ResourceManager.h"
#include "Renderer.h"
#include "DeadFlag.h"
#include "LineObject.h"
#include "ThunderStrike.h"
#include "LightningBolt.h"

void LightningWeapon::Init()
{
    attackSpeed = 1;
    radius = 32;
    Damage = 3;
}

bool LightningWeapon::CanAttack()
{
    return IsCoolTimeEnd();
}

void LightningWeapon::Attack(Vector2 pos)
{
    m_lastAttackTime = Time::GetTime();

    Strike(pos);
}

void LightningWeapon::Update()
{
    if (!isAutoStrike)
        return;

    m_autoStrikeTimer += fDT;
    if (m_autoStrikeTimer < autoStrikeDelay)
        return;
    m_autoStrikeTimer -= autoStrikeDelay;

    vector<Object*> enemies = GET_SINGLE(EnemyManager)->GetAliveEnemies();
    if (enemies.empty())
        return;

    Object* target = enemies[rand() % enemies.size()];
    Strike(target->GetPos());
}

void LightningWeapon::Reset()
{
    m_lastAttackTime = -1000.f;
    m_stackDamage = 0.f;
    m_autoStrikeTimer = 0.f;
}

void LightningWeapon::Strike(Vector2 pos)
{
    // 바로 때리지 않고 낙뢰 연출(ThunderStrike)부터 만든다
    // 먹구름이 다 커지고 번개가 치는 순간에 연출 쪽에서 Hit을 부른다
    SpawnStrikeEffect(pos);
}

void LightningWeapon::Hit(Vector2 pos)
{
    vector<Object*> hits = CircleAttack(pos, GetRadius(), GetDamage());

    AddStack((int)hits.size());

    if (isChain && !hits.empty())
    {
        // 모든 줄기가 같이 써서 이미 맞은 적은 다시 안 맞음 (줄기마다 다른 적으로 갈라짐)
        // set 안 쓴 이유 -> set비교 연산자 만들고 vector로 형변환 때려야 하는데 귀찮아서
        vector<Object*> hitEnemies = hits;
        for (int i = 0; i < chainBoltCount; ++i)
            Chain(hits[0], hitEnemies);
    }
}

void LightningWeapon::Chain(Object* start, vector<Object*>& hitEnemies)
{
    Object* cur = start;
    for (int i = 0; i < chainCount; ++i)
    {
        // 아직 안 맞은 적 중 가장 가까운 적
        Object* next = nullptr;
        float nearest = chainRange * chainRange;
        for (Object* enemy : GET_SINGLE(EnemyManager)->GetEnemies())
        {
            if (enemy->IsDead() || !enemy->IsActive())
                continue;
            if (std::find(hitEnemies.begin(), hitEnemies.end(), enemy) != hitEnemies.end())
                continue;

            float dist = (enemy->GetPos() - cur->GetPos()).LengthSquared();
            if (dist > nearest)
                continue;
            nearest = dist;
            next = enemy;
        }
        if (next == nullptr)
            return;

        SpawnChainEffect(cur->GetPos(), next->GetPos());

        Health* health = next->GetComponent<Health>();
        if (health != nullptr)
            health->TakeDamage((long long)std::round(GetDamage()));// round 반올림
        AddStack(1);

        hitEnemies.push_back(next);
        cur = next;
    }
}

void LightningWeapon::AddStack(int hitCount)
{
    if (!isStackDamage || hitCount <= 0)
        return;

    m_stackDamage = std::min(m_stackDamage + stackDamagePerHit * hitCount, maxStackDamage);
}

void LightningWeapon::SpawnStrikeEffect(Vector2 pos)
{
    Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
    if (scene == nullptr)
        return;

    // 먹구름, 번개 줄기, 바닥 섬광을 차례로 보여 주는 낙뢰 연출
    ThunderStrike* strike = scene->AddObject<ThunderStrike>(Layer::Effect);
    strike->SetPos(pos);
}

void LightningWeapon::SpawnChainEffect(Vector2 start, Vector2 end)
{
    Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
    if (scene == nullptr)
        return;

    // 적에서 적으로 튕기는 꺾인 번개 선
    LightningBolt* bolt = scene->AddObject<LightningBolt>(Layer::Effect);
    bolt->SetLine(start, end);
}
