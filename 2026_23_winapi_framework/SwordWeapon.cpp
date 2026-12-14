#include "pch.h"
#include "SwordWeapon.h"
#include "Object.h"
#include "EnemyManager.h"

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

    // �ٸ� �������� ȸ��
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

    // Ȯ�������� �߰� ȸ��
    if (isExtraSpin && rand() % 100 < (int)(extraSpinChance * 100.f))
    {
        m_extraSpins.push_back({ pos, Time::GetTime() + extraSpinDelay });
    }
}

void SwordWeapon::Update()
{
    float now = Time::GetTime();

    // �ð��� �� �߰� ȸ���� �̾Ƽ� ����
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
    CircleAttack(pos, radius, Damage);

    EventBus<SwordAttackEffectEvt>::Raise({ pos });
}
