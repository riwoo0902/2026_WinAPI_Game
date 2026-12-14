#pragma once

struct ButtonEvt
{

};

struct SwordAttackEffectEvt
{
public:
	Vector2 pos;
};

struct LightningAttackEffectEvt
{
public:
	Vector2 pos;
};

struct LightningChainEffectEvt
{
public:
	Vector2 start;
	Vector2 end;
};

struct GoldChangedEvt
{

};

struct DiaChangedEvt
{

};