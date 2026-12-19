#pragma once
#include "Scene.h"

class IrisEffect;
class RoundIntro;
class KillGauge;
class YKJScene : public Scene
{
private:
    enum class BattleState { Intro, Play, End };
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;
    void OnRelease() override;
private:
    void IntroUpdate();
    void SpawnEnemie();
    void BurstSpawn();
    void NextRound();
    int GetTargetKill() const;
    int GetMaxEnemy() const;
    long long GetEnemyHp() const;
private:
    float m_spawnTimer = 0.f;
    int m_spawnCount = 0;
    float m_remainTime = 0.f;
    BattleState m_state = BattleState::Intro;
    float m_stateTimer = 0.f;   // 지금 상태가 된 뒤로 흐른 시간
    float m_endTimer = 0.f;
    Object* m_range = nullptr;
    IrisEffect* m_iris = nullptr;   // 씬이 시작될 때 화면을 여는 전환 효과
    RoundIntro* m_intro = nullptr;  // 라운드 시작 연출
    int m_round = 1;                // 지금 몇 번째 라운드인지
    KillGauge* m_gauge = nullptr;   // 이번 라운드에서 잡은 수를 보여 주는 막대
};
