#include "pch.h"
#include "YKJResource.h"
#include "ResourceManager.h"

void YKJResource::LoadResource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"BattleBackGround", L"Texture\\battle_background.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Cloud", L"Texture\\cloud.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"SlimeShadow", L"Texture\\slime_shadow.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"AttackCircle", L"Texture\\attack_circle.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"AttackCircleFill", L"Texture\\attack_circle_fill.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"HitParticle", L"Texture\\hit_particle.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"GoldIcon", L"Texture\\gold_icon.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TitleLogo", L"Texture\\title_logo.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"SignStartNormal", L"Texture\\sign_start_normal.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"SignStartHover", L"Texture\\sign_start_hover.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"SignQuitNormal", L"Texture\\sign_quit_normal.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"SignQuitHover", L"Texture\\sign_quit_hover.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"RoundText", L"Texture\\round_text.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"RoundDigits", L"Texture\\round_digits.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"IrisHole", L"Texture\\iris_hole.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"ThunderCloud", L"Texture\\thunder_cloud.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"LightningImpact", L"Texture\\lightning_impact.bmp");
}
