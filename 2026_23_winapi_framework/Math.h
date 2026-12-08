#pragma once

class Math
{
public:
	static bool InBox(Vector2 center, Vector2 size, Vector2 target)
	{
		if (target.x < center.x - (size.x / 2) || target.x > center.x + (size.x / 2)) return false;
		if (target.y < center.y - (size.y / 2) || target.y > center.y + (size.y / 2)) return false;
		return true;
	}
	static bool InCircle(Vector2 center, float radius, Vector2 target)
	{
		float distance = (target - center).LengthSquared();
		float circleDistance = radius * radius;
		return distance <= circleDistance;
	}
	static bool InCircle(Vector2 center, float radius, Vector2 target, float targetradius)
	{
		float r = (center - target).LengthSquared();
		float r2 = radius + targetradius;
		return r <= (r2 * r2);
	}

	static Vector2 BoxClamp(Vector2 center, Vector2 size, Vector2 value)
	{
		Vector2 half = size / 2;
		Vector2 min = center - half;
		Vector2 max = center + half;

		if (value.x < min.x) value.x = min.x;
		else if (value.x > max.x) value.x = max.x;

		if (value.y < min.y) value.y = min.y;
		else if (value.y > max.y) value.y = max.y;

		return value;
	}
};