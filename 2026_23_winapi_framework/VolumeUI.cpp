#include "pch.h"
#include "VolumeUI.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "SoundManager.h"

// 가장 큰 단계. 단계를 이 값으로 나눈 것이 실제 소리 크기(0 ~ 1)가 된다
constexpr int MAX_LEVEL = 10;
// 눈금 한 칸의 크기와 칸 사이 간격
constexpr float PIP_WIDTH = 8.f;
constexpr float PIP_HEIGHT = 20.f;
constexpr float PIP_GAP = 4.f;
// 눈금 한 칸에서 다음 칸까지의 거리, 눈금 10칸 전체의 폭
constexpr float PIP_STEP = PIP_WIDTH + PIP_GAP;
constexpr float BAR_WIDTH = PIP_STEP * MAX_LEVEL - PIP_GAP;
// 이름 그림이 눈금 가운데에서 왼쪽으로 얼마나 떨어져 있는지
constexpr float LABEL_OFFSET = 122.f;

// 처음 단계: 배경음악은 절반(5), 효과음은 최대(10)
int VolumeUI::s_levels[(int)VolumeType::END] = { 5, 10 };

VolumeUI::VolumeUI()
{
	m_onTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumePipOn");
	m_offTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumePipOff");
	SetType(VolumeType::BGM);
}

void VolumeUI::SetType(VolumeType type)
{
	m_type = type;

	if (type == VolumeType::BGM)
		m_labelTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumeLabelBgm");
	else
		m_labelTex = GET_SINGLE(ResourceManager)->GetTexture(L"VolumeLabelSfx");
}

void VolumeUI::Change(int delta)
{
	// 0보다 작아지거나 MAX_LEVEL보다 커지지 않게 막는다
	int level = s_levels[(int)m_type] + delta;
	s_levels[(int)m_type] = std::clamp(level, 0, MAX_LEVEL);

	Apply(m_type);
}

void VolumeUI::Apply(VolumeType type)
{
	// 단계(0 ~ 10)를 소리 크기(0 ~ 1)로 바꾼다. 정수끼리 나누면 소수점이 버려져서 float로 바꿔 나눈다
	float volume = (float)s_levels[(int)type] / MAX_LEVEL;

	if (type == VolumeType::BGM)
		GET_SINGLE(SoundManager)->SetBGMVolume(volume);
	else
		GET_SINGLE(SoundManager)->SetSFXVolume(volume);
}

void VolumeUI::Render(HDC hdc)
{
	Vec2 pos = GetPos();

	// 이름 그림은 그림 크기 그대로 눈금 왼쪽에 그린다
	if (m_labelTex != nullptr)
	{
		Vec2 labelSize = { (float)m_labelTex->GetWidth(), (float)m_labelTex->GetHeight() };
		Utils::DrawTexture(hdc, m_labelTex, pos + Vec2(-LABEL_OFFSET, 0.f), labelSize);
	}

	// 눈금 10칸을 왼쪽부터 그린다. 지금 단계보다 앞에 있는 칸만 켜진 그림으로 그린다
	int level = s_levels[(int)m_type];
	float startX = pos.x - BAR_WIDTH / 2.f + PIP_WIDTH / 2.f;   // 첫 칸의 가운데 x
	for (int i = 0; i < MAX_LEVEL; ++i)
	{
		Texture* tex = (i < level) ? m_onTex : m_offTex;
		Utils::DrawTexture(hdc, tex, { startX + PIP_STEP * i, pos.y }, { PIP_WIDTH, PIP_HEIGHT });
	}
}
