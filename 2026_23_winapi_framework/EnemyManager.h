#pragma once

class Object;
class EnemyManager
{
    DECLARE_SINGLE(EnemyManager);
public:
    void Register(Object* enemy);
    void Unregister(Object* enemy);
    void AddKill() { ++m_killCount; }
    void ResetKillCount() { m_killCount = 0; }
public:
    const vector<Object*>& GetEnemies() const { return m_enemies; }
    // 죽지 않고 활성화된 적만 새로 모아서 준다. 랜덤으로 뽑을 때만 쓰고, 그냥 돌 때는 GetEnemies()
    vector<Object*> GetAliveEnemies() const;
    int GetKillCount() const { return m_killCount; }
private:
    vector<Object*> m_enemies;   // 살아있는 적 명단
    int m_killCount = 0;
};
