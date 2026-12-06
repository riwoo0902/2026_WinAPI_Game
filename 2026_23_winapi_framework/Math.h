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
};