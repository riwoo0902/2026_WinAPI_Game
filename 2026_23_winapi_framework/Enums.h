#pragma once

enum class Layer
{
	BackGround,
	Default,
	Enemy,
	Player,
	PlayerBullet,
	EnemyBullet,
	Effect,
	UI,
	END
};

enum class BrushType
{
	Hollow,
	Pink,
	END
};

enum class PenType
{
	Green,
	Red,
	END
};

enum class FontType
{
	TITLE, INGAME, END
};

enum class TechTreeState
{
	Upgrade, CanUpgrade, None
};