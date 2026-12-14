#pragma once
#include "Scene.h"

class LrwScene : public Scene
{
public:
    // Scene을(를) 통해 상속됨
    void Init() override;
    void OnUpdate() override;
    void OnRender(HDC hdc) override;
    void OnRelease() override;
private:
    void SpawnEnemie();
    void SwordEffect(Vector2 pos);
    void LightningEffect(Vector2 pos);
    void LightningChainEffect(Vector2 start, Vector2 end);
    void UnlockAllWeapons();
    void BuffAllWeapons();
private:
    float m_spawnTimer = 0.f;
    int m_spawnCount = 0;
    float m_remainTime = 0.f;
    bool m_isGameEnd = false;
    float m_endTimer = 0.f;
    Object* m_range = nullptr;
private:
    EventHandle m_swordEffectHandle;
    EventHandle m_LightningEffectHandle;
    EventHandle m_LightningChainEffectHandle;
};
