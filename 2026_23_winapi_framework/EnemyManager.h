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
    int GetKillCount() const { return m_killCount; }
private:
    vector<Object*> m_enemies;   // 살아있는 적 명단
    int m_killCount = 0;
};
