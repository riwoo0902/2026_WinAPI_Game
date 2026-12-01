#include "pch.h"
#include "GameScene.h"
#include "Player.h"
#include "SceneManager.h"
#include "Enemy.h"
#include "Formation.h"
#include "CollisionManager.h"

void GameScene::Init()
{
	auto* cm = GET_SINGLE(CollisionManager);

	cm->SetLayerCollision(Layer::PlayerBullet, Layer::Enemy, true);
	cm->SetLayerCollision(Layer::Player, Layer::Enemy, true);

	Object* formation = AddObject<Formation>(Layer::Default);
	formation->SetPos({ WINDOW_WIDTH / 2, 75 });

	for (int i = 0; i < 5; i++)
	{
		Enemy* enemy = AddObject<Enemy>(Layer::Enemy);
		enemy->SetSize({ 25, 25 });
		if (i == 2)
		{
			enemy->Scale(2.5f);
			enemy->SetZOrder(1);
		}
		enemy->SetDormation(formation, {(i-2) * 20 , 0});
	}

	for (int i = 0; i < 1000; i++)
	{
		Enemy* enemy = AddObject<Enemy>(Layer::Enemy);
		enemy->SetSize({ 25, 25 });
		enemy->SetDormation(formation, { (i - 2) * 20 , 0 });
	}

	Player* player = AddObject<Player>(Layer::Player);
	player->SetPos({ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 });
	//player->SetSize({ 100, 100 });

}

void GameScene::OnUpdate()
{
	m_fade = std::max(0.f, m_fade - fDT / 1.f);
	if (GET_KEYDOWN(Key::C))
		Time::HitStop(0.1f);

	Time::SetScale(GET_KEY(Key::V) ? 0.5f : 1.f);

	if (GET_KEYDOWN(Key::ESC))
		GET_SINGLE(SceneManager)->LoadScene(L"Title");

}

void GameScene::OnRender(HDC hdc)
{
	if (m_fade > 0.f)
		Utils::DrawAlpha(hdc,
			{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 },
			{ WINDOW_WIDTH , WINDOW_HEIGHT },
			RGB(0, 0, 0), (BYTE)(m_fade * 255.f));


}


