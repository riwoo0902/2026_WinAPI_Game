#include "pch.h"
#include "SwordWeapon.h"
#include "Object.h"
#include "EnemyManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Animator.h"

void SwordWeapon::Init()
{
    attackSpeed = 1;
    radius = 32;
    Damage = 1;
    AdditionalAttack = 0;
}

bool SwordWeapon::CanAttack()
{
    return IsCoolTimeEnd();
}

void SwordWeapon::Attack(Vector2 pos)
{
    m_lastAttackTime = Time::GetTime();

    SwordAttack(pos);

    // 다른 곳에서도 회전
    if (isAdditionalAttack)
    {
        vector<Object*> enemies = GET_SINGLE(EnemyManager)->GetAliveEnemies();
        int enemyCount = (int)enemies.size();
        for (int i = 0; i < AdditionalAttack && enemyCount > 0; ++i)
        {
            int j = rand() % enemyCount;
            SwordAttack(enemies[j]->GetPos());
        }
    }

    // 확률적으로 추가 회전
    if (isExtraSpin && rand() % 100 < (int)(extraSpinChance * 100.f))
    {
        m_extraSpins.push_back({ pos, Time::GetTime() + extraSpinDelay });
    }
}

void SwordWeapon::Update()
{
    float now = Time::GetTime();

    // 시간이 된 추가 회전만 뽑아서 실행
    vector<Vector2> spinPos;
    for (const ExtraSpin& spin : m_extraSpins)
    {
        if (spin.time <= now)
            spinPos.push_back(spin.pos);
    }
    std::erase_if(m_extraSpins, [now](const ExtraSpin& spin) { return spin.time <= now; });

    for (Vector2 pos : spinPos)
        SwordAttack(pos);
}

void SwordWeapon::Reset()
{
    m_lastAttackTime = -1000.f;
    m_extraSpins.clear();
}

void SwordWeapon::SwordAttack(Vector2 pos)
{
    CircleAttack(pos, GetRadius(), GetDamage());

    SpawnSwordEffect(pos);
}

void SwordWeapon::SpawnSwordEffect(Vector2 pos)
{
    Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
    if (scene == nullptr)
        return;

    Object* effect = scene->AddObject<Object>(Layer::Effect);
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
