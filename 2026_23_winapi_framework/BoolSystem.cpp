#include "pch.h"
#include "BoolSystem.h"

bool BoolSystem::Delay(wstring key, ULONGLONG delay)
{
	if (GetDeltaTime(lastDelayTimeDict[key]) < delay) return false;
	lastDelayTimeDict[key] = Time::GetTime();
	return true;
}

ULONGLONG BoolSystem::GetDeltaTime(ULONGLONG lastTime)
{
	return Time::GetTime() - lastTime;
}
