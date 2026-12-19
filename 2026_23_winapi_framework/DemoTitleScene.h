#pragma once
#include "Scene.h"

class IrisEffect;
class VolumeUI;
enum class VolumeType;

// 왼쪽에는 로고와 버튼, 오른쪽에서는 게임이 스스로 플레이되는 타이틀 화면
class DemoTitleScene : public Scene
{
public:
	// Scene을(를) 통해 상속됨
	void Init() override;
	void OnUpdate() override;
	void OnRelease() override;
private:
	void InitCamera();
	void InitBackground();
	void InitSlimes();
	void InitAttackRange();
	void InitPanel();
	void InitGameTitleImage();
	void InitStartButton();
	void InitQuitButton();
	void InitVolume();
	void InitIris();
	void InitSound();
private:
	void AddVolumeRow(VolumeType type, float y);
	void AddVolumeButton(VolumeUI* volume, int delta, float x, float y);
private:
	void DropSlimes();
	void GameStart();
	void GameQuit();
private:
	float m_dropTimer = 0.f;
	IrisEffect* m_iris = nullptr;   // START를 눌렀을 때 화면을 닫는 전환 효과
};
