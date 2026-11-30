#pragma once
#include "Scene.h"

template<typename T>
concept SceneType = std::is_convertible_v<T*, Scene*>;

class SceneManager
{
	DECLARE_SINGLE(SceneManager);

public:
	void Init();
	void Update();
	void Render(HDC hdc);
	void Release();
	void Flush();
public:
	void LoadScene(const wstring& name);
	Scene* GetCurScene() const { return m_curScene; }
private:
	template<SceneType T>
	void RegisterScene(const wstring& name)
	{
		if (m_scenes.contains(name))
			return;
		m_scenes[name] = std::make_unique<T>();
	}

private:
	Scene* m_curScene = nullptr;
	Scene* m_nextScene = nullptr;
	std::unordered_map<wstring, std::unique_ptr<Scene>> m_scenes;

};

