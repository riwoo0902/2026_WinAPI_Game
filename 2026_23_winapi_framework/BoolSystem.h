#pragma once
#include <unordered_map>

class BoolSystem
{
private:
	static std::unordered_map<wstring, ULONGLONG> lastDelayTimeDict;

public:
	static bool Delay(wstring key, ULONGLONG delay);

private:
	static ULONGLONG GetDeltaTime(ULONGLONG lastTime);

};

