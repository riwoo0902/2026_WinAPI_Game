#include "pch.h"
#include "ThunderStrike.h"
#include "Texture.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "WeaponManager.h"
#include "LightningWeapon.h"
#include "LightningBolt.h"

// 한 단계의 길이. 낙뢰가 시작된 순간부터 0.065초마다 단계가 하나씩 올라간다
const float STEP_TIME = 0.065f;
const int STRIKE_STEP = 6;   // 번개가 치는 단계 (이때 데미지를 준다)
const int END_STEP = 11;     // 끝나는 단계

// 단계마다 보여 줄 먹구름 칸 번호 (0 아주 작음, 1 작음, 2 중간, 3 다 큼, 4 흩어진 조각)
// 0~2단계에 생기고, 3~7단계는 다 큰 채로 있고, 8~10단계에 사라진다
const int CLOUD_FRAME[END_STEP] = { 0, 1, 2, 3, 3, 3, 3, 3, 2, 1, 4 };

// 먹구름 시트의 한 칸 크기
const int CLOUD_WIDTH = 40;
const int CLOUD_HEIGHT = 28;
// 바닥 섬광 시트의 한 칸 크기, 칸 수, 한 칸을 보여 주는 시간
const int IMPACT_WIDTH = 48;
const int IMPACT_HEIGHT = 32;
const int IMPACT_COUNT = 4;
const float IMPACT_FRAME_TIME = 0.05f;

const float SIZE_SCALE = 2.f;         // 슬라임 그림과 같은 배율
const float CLOUD_OFFSET_Y = 110.f;   // 먹구름이 번개가 닿는 점보다 얼마나 위에 뜨는지
const float BOLT_START_Y = 14.f;      // 번개 줄기가 먹구름 한가운데보다 얼마나 아래에서 시작하는지

ThunderStrike::ThunderStrike()
{
	m_cloudTex = GET_SINGLE(ResourceManager)->GetTexture(L"ThunderCloud");
	m_impactTex = GET_SINGLE(ResourceManager)->GetTexture(L"LightningImpact");
}

void ThunderStrike::Update()
{
	// 흐른 시간을 한 단계의 길이로 나누면 지금 몇 번째 단계인지 나온다
	m_timer += fDT;
	m_step = (int)(m_timer / STEP_TIME);

	// 번개가 치는 단계가 되면 딱 한 번만 친다
	if (!m_isStruck && m_step >= STRIKE_STEP)
	{
		m_isStruck = true;
		Strike();
	}

	if (m_step >= END_STEP)
		Destroy();
}

void ThunderStrike::Render(HDC hdc)
{
	if (m_step >= END_STEP)
		return;

	// 먹구름 : 번개가 닿는 점의 위쪽에, 지금 단계에 맞는 칸을 그린다
	Vec2 pos = GetPos();
	Vec2 cloudPos = { pos.x, pos.y - CLOUD_OFFSET_Y };
	DrawFrame(hdc, m_cloudTex, CLOUD_FRAME[m_step], CLOUD_WIDTH, CLOUD_HEIGHT, cloudPos);

	if (!m_isStruck)
		return;

	// 바닥 섬광 : 번개가 친 순간부터 0.05초마다 다음 칸으로 넘기면서 한 번만 재생한다
	float impactTime = m_timer - STRIKE_STEP * STEP_TIME;
	int impactFrame = (int)(impactTime / IMPACT_FRAME_TIME);
	if (impactFrame < IMPACT_COUNT)
		DrawFrame(hdc, m_impactTex, impactFrame, IMPACT_WIDTH, IMPACT_HEIGHT, pos);
}

void ThunderStrike::Strike()
{
	Vec2 pos = GetPos();

	// 먹구름 아래쪽에서 땅까지 번개 줄기를 긋는다
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene != nullptr)
	{
		LightningBolt* bolt = scene->AddObject<LightningBolt>(Layer::Effect);
		bolt->SetZOrder(GetZOrder() - 1);   // 먹구름과 섬광보다 먼저 그려져서 그 뒤에 깔리게
		bolt->SetLine({ pos.x, pos.y - CLOUD_OFFSET_Y + BOLT_START_Y }, pos);
	}

	// 데미지와 연쇄는 번개 무기가 계산한다
	LightningWeapon* weapon = GET_SINGLE(WeaponManager)->lightning;
	if (weapon != nullptr)
		weapon->Hit(pos);
}

void ThunderStrike::DrawFrame(HDC hdc, Texture* tex, int frame, int frameWidth, int frameHeight, Vec2 center)
{
	if (tex == nullptr)
		return;

	// 화면에 그릴 크기
	int width = (int)(frameWidth * SIZE_SCALE);
	int height = (int)(frameHeight * SIZE_SCALE);

	// 시트에서 frame번째 칸만 잘라서, center가 그림의 한가운데에 오도록 그린다
	// 분홍색(255, 0, 255)은 투명색이라 그려지지 않는다
	::TransparentBlt(hdc, (int)center.x - width / 2, (int)center.y - height / 2, width, height,
		tex->GetTextureDC(), frameWidth * frame, 0, frameWidth, frameHeight, RGB(255, 0, 255));
}
