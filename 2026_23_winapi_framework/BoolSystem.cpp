#include "pch.h"
#include "BoolSystem.h"

std::unordered_map<wstring, ULONGLONG> BoolSystem::lastDelayTimeDict;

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
