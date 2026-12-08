#include "pch.h"
#include "LrwResource.h"
#include "ResourceManager.h"

void LrwResource::LoadResource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"TechTreeBackGround", L"Texture\\TechTree\\TechTreeBackGround.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"TreeNodeFrame", L"Texture\\Tree\\TreeNodeFrame.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"SwordIcon", L"Texture\\TechTree\\Icon_SkillIcon_Attack.bmp");

}
