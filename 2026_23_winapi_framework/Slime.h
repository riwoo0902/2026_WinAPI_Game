#pragma once
#include "Object.h"

class Animator;
class Animation;
class Health;
class Texture;
class Slime :
	public Object
{
public:
	Slime();
	~Slime() override;
	void Update() override;
	void Render(HDC hdc) override;
public:
	void SetReward(bool reward) { m_giveReward = reward; }
	void SetColor(int color);
	void SetMaxHp(long long maxHp);
	void EnterFrom(Vec2 startPos);
	void Land();
public:
	// 시트의 Hop 줄에서 그림 한 장만 보여 주는 애니메이션을 만든다 (착지, 낙하 그림에 쓴다)
	// 객체 없이 Slime::AddHopFrame(...)으로 부를 수 있게 static으로 뒀다
	static Animation* AddHopFrame(Animator* animator, const wstring& name, int color, int frame);
	static int GetRandomColor();
private:
	virtual	void Hop();
	void OnHit();
	void OnDead();
	void SetFlash(bool flash);
	void UpdateSquash();
	int GetShade() const;
	void SetTarget();
private:
	Animator* m_animator;
	Animation* m_idle = nullptr;
	Animation* m_hop = nullptr;
	Animation* m_land = nullptr;
	Health* m_health = nullptr;
	int m_color = 0;
	float m_flashTimer = 0.f;   // 맞고 나서 하얗게 보이는 남은 시간
	float m_landTimer = 0.f;    // 착지하고 나서 납작하게 있는 남은 시간
	float m_squashTimer = 0.f;  // 맞고 나서 찌그러져 있는 남은 시간
	float m_squashOffset = 0.f; // 찌그러진 동안 발밑을 맞추려고 아래로 내려 둔 거리
	Vec2 m_baseSize;            // 찌그러지기 전 원래 크기
	Texture* m_shadowTex = nullptr;
	Vec2 m_target;
	Vec2 m_dir;
	float m_timer = 0.f;
	bool m_isHopping = false;   // 점프 애니메이션 재생 중
	bool m_isJumping = false;   // 그중에서 공중에 떠 있는 동안
	bool m_giveReward = true;   // 죽을 때 골드와 처치 수를 올릴지
	bool m_isEntering = false;  // 화면 밖에서 안으로 들어오는 중
};
