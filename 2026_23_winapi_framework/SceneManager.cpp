#include "pch.h"
#include "SceneManager.h"
#include "TitleScene.h"
#include "GameScene.h"
#include "YKJScene.h"
#include "LrwScene.h"
#include "TechTreeScene.h"
#include "CollisionManager.h"

void SceneManager::Init()
{
	RegisterScene<TitleScene>(L"Title");
	RegisterScene<GameScene>(L"Game");
	RegisterScene<YKJScene>(L"YKJ");
	RegisterScene<LrwScene>(L"LRW");
	RegisterScene<TechTreeScene>(L"TechTree");
	LoadScene(L"Title");
}

void SceneManager::Update()
{
	if (m_curScene != nullptr)
		m_curScene->Update();

	/*if (m_nextScene != nullptr)
	{
		GET_SINGLE(CollisionManager)->Clear();
		if (m_curScene != nullptr)
			m_curScene->Release();
		m_curScene = m_nextScene;
		m_nextScene = nullptr;
		m_curScene->Init();
	}*/

}

void SceneManager::Render(HDC hdc)
{
	if (m_curScene != nullptr)
		m_curScene->Render(hdc);
}

void SceneManager::Release()
{
	/*for (auto& [name, scene] : m_scenes)
	{
		scene->Release();
		SAFE_DELETE(scene);
	}*/
	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();
	m_scenes.clear();
	m_curScene = nullptr;

	
}

void SceneManager::Flush()
{
	if (m_curScene != nullptr)
		m_curScene->Flush();

	if (m_nextScene == nullptr)
		return;

	GET_SINGLE(CollisionManager)->Clear();
	if (m_curScene != nullptr)
		m_curScene->Release();

	m_curScene = m_nextScene;
	m_nextScene = nullptr;
	Time::Reset();
	m_curScene->Init();
	m_curScene->Flush();
}

void SceneManager::LoadScene(const wstring& name)
{
	auto iter = m_scenes.find(name);
	if (iter == m_scenes.end())
		return;
	//if (m_curScene != nullptr)
	//	m_curScene->Release();
	m_nextScene = iter->second.get();
	//m_curScene->Init();
}


