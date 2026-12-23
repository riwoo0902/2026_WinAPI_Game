#pragma once
#include "Object.h"
#include "IUIObject.h"

// 이번 라운드에서 슬라임을 얼마나 잡았는지 보여 주는 막대
// 슬라임이 죽으면 그 자리에서 알갱이가 나와 막대로 날아오고, 닿을 때마다 한 칸씩 찬다
// 목표 수만큼 다 차면 막대가 밝게 부풀었다가 사라지고 새 막대가 나타난다
class KillGauge :
    public Object, public IUIObject
{
public:
    KillGauge();
public:
    void Update() override;
    void Render(HDC hdc) override;
public:
    // 슬라임이 죽을 때 부른다. 슬라임은 막대가 어디 있는지 모르니까 죽은 위치만 적어 두고 간다
    static void ReportKill(Vec2 pos);
public:
    // 전투가 시작될 때 부른다. 빈 막대로 시작한다
    void Start(int target);
    // 이번 라운드의 목표 수만큼 실제로 잡았는지. 알갱이가 아직 날아오는 중이어도 센다
    bool IsCleared() const { return m_killCount + (int)s_reports.size() >= m_killTarget; }
    // 라운드가 넘어갈 때 부른다. 처치 수는 바로 다음 라운드 것으로 바뀌고,
    // 막대는 알갱이가 다 도착해서 꽉 찬 뒤에 알아서 다음 막대로 바뀐다
    void NextRound(int target, int round);
private:
    // 막대가 다 찼을 때 지금 막대를 치우고 다음 라운드의 막대를 꺼낸다
    void NextGauge(int target, int round);
    // 막대가 다 찼는지 (터지는 연출이 도는 동안은 아니라고 답한다)
    bool IsFull() const { return !m_isBurst && m_current >= m_target; }
private:
    // 막대가 꽉 차기를 기다리는 다음 라운드
    struct NextInfo
    {
        int target;
        int round;
    };
    // 날아오는 알갱이의 상태
    enum class OrbState
    {
        PopOut,     // 죽은 자리에서 바깥으로 튀어나오는 중
        Wait,       // 떠서 차례를 기다리는 중
        Fly,        // 막대로 날아가는 중
    };
    struct Orb
    {
        OrbState state;
        Vec2 start;     // 슬라임이 죽은 자리
        Vec2 hover;     // 튀어나와서 떠 있는 자리
        Vec2 target;    // 날아가서 닿을 칸의 자리
        float timer;    // 지금 상태가 된 뒤로 흐른 시간
    };
private:
    void TakeReports();
    void FinishOldOrbs();
    void OpenNextGauge();
    void UpdateOrbs();
    void DepartOrb();
    void Arrive();
    Vec2 GetOrbPos(const Orb& orb, float rate) const;
    Vec2 GetCellPos(int index) const;
private:
    void RenderGauge(HDC hdc, float scale, int count, int target, bool isBright);
    void RenderOrbs(HDC hdc);
    void RenderRoundText(HDC hdc);
private:
    static vector<Vec2> s_reports;   // 아직 알갱이로 만들지 않은, 슬라임이 죽은 위치들
private:
    // 실제 라운드 진행. 막대 연출과 상관없이 슬라임이 죽는 대로 센다
    int m_killCount = 0;        // 이번 라운드에서 잡은 수
    int m_killTarget = 1;       // 이번 라운드의 목표 수
    vector<NextInfo> m_nexts;   // 이미 넘어갔지만 막대에는 아직 안 나온 라운드들 (먼저 넘어간 것부터)
private:
    // 막대에 보이는 값. 알갱이가 도착할 때마다 차기 때문에 실제보다 조금 늦다
    int m_current = 0;   // 지금 차 있는 칸 수
    int m_target = 1;    // 지금 보이는 막대의 칸 전체 개수
    int m_round = 1;
private:
    vector<Orb> m_orbs;
    float m_departTimer = 0.f;  // 다음 알갱이가 출발할 때까지 남은 시간
    int m_streak = 0;           // 쉬지 않고 이어서 출발한 알갱이 수. 많을수록 출발 간격이 짧아진다
    float m_tickTimer = 1.f;    // 마지막으로 칸이 찬 뒤 흐른 시간
private:
    bool m_isBurst = false;     // 터지는 연출이 진행 중인지
    float m_burstTimer = 0.f;   // 연출을 시작한 뒤 흐른 시간
    int m_burstTarget = 1;      // 터지기 직전 막대의 칸 수 (부푸는 동안 그릴 막대)
    int m_chain = 0;            // 알갱이가 남은 채로 연달아 넘어간 횟수. 많을수록 화면이 세게 흔들린다
    float m_labelTimer = 0.f;   // "ROUND N" 글씨가 나온 뒤 흐른 시간
};
