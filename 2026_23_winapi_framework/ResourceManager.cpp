#include "pch.h"
#include "ResourceManager.h"
#include "LrwResource.h"
#include "YKJResource.h"

bool ResourceManager::Init()
{
	wchar_t pathBuf[MAX_PATH] = {};
	GetModuleFileName(nullptr, pathBuf, MAX_PATH);
	fs::path parentPath = fs::path(pathBuf).parent_path();
	m_resPath = parentPath.parent_path() / L"build" / L"Resource";
	// 배포한 build 폴더의 이름이 바뀌어도 실행되도록, exe 옆의 Resource 폴더도 찾아본다
	if (!fs::exists(m_resPath))
		m_resPath = parentPath / L"Resource";
	if (!fs::exists(m_resPath))
		return false;
	RegisterTextures();
	RegisterBrushes();
	RegisterPens();
	return true;
}
void ResourceManager::RegisterBrushes()
{
	m_brushes[(int)BrushType::Pink] = ::CreateSolidBrush(RGB(255, 0, 255));
	m_brushes[(int)BrushType::Hollow] = (HBRUSH)::GetStockObject(HOLLOW_BRUSH);
}

void ResourceManager::RegisterPens()
{
	m_pens[(int)PenType::Green] = ::CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
	m_pens[(int)PenType::Red] = ::CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	m_pens[(int)PenType::TreeLine] = ::CreatePen(PS_SOLID, 10, RGB(0, 0, 0));
	m_pens[(int)PenType::Lightning] = ::CreatePen(PS_SOLID, 3, RGB(255, 240, 120));
	m_pens[(int)PenType::TreeUpgrade] = ::CreatePen(PS_SOLID, 6, RGB(242, 180, 65));
	m_pens[(int)PenType::TreeLineHint] = ::CreatePen(PS_SOLID, 10, RGB(110, 110, 110));
}

void ResourceManager::Release()
{
	for (int i = 0; i < (int)PenType::END; ++i)
	{
		::DeleteObject(m_pens[i]);
	}
	for (int i = 1; i < (int)BrushType::END; ++i)
	{
		::DeleteObject(m_brushes[i]);
	}

	m_textures.clear();
}

Texture* ResourceManager::GetTexture(const wstring& key) const
{
	auto iter = m_textures.find(key);
	if (iter == m_textures.end())
		return nullptr;
	return iter->second.get();
}

void ResourceManager::RegisterTextures()
{

	LoadTexture(L"StartBtn", L"Texture\\Title\\StartBtn.bmp");
	LoadTexture(L"GameName", L"Texture\\Title\\GameName.bmp");

	LoadTexture(L"TechTreeBtn", L"Texture\\Menu\\TechTreeBtn.bmp");
	LoadTexture(L"WeaponBtn", L"Texture\\Menu\\WeaponBtn.bmp");

	LoadTexture(L"RangeCircle", L"Texture\\range_circle.bmp");
	LoadTexture(L"Slime", L"Texture\\slime.bmp");

	LoadTexture(L"ExitBtn", L"Texture\\ExitBtn.bmp");

	GET_SINGLE(LrwResource)->LoadResource();
	GET_SINGLE(YKJResource)->LoadResource();
}

void ResourceManager::LoadTexture(const wstring& key, const wstring& path)
{
	fs::path filePath = m_resPath / path;
	auto tex = std::make_unique<Texture>();
	tex->Load(filePath.wstring());
	m_textures[key] = std::move(tex);
}

