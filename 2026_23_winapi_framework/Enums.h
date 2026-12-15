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
	TreeLine,
	Lightning,
	TreeUpgrade,
	TreeLineHint,
	END
};

enum class FontType
{
	TITLE, INGAME, END
};

enum class WeaponType
{
	Default, Sword, Lightning, Gas, Turret
};