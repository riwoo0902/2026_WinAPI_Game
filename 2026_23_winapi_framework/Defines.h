#pragma once

#define SAFE_DELETE(ptr) if(ptr != nullptr) delete ptr;

#define DECLARE_SINGLE(className)                         \
private:						                          \
	className() = default;                                \
public:							                          \
	className(const className&) = default;                \
	className& operator = (const className&) = default;   \
public:							                          \
	static className* GetInst()                           \
	{							                          \
		static className inst;                            \
		return &inst;			                          \
	}	

#define CopySealed(ClassName)                             \
public:							                          \
	ClassName(const ClassName&) = default;                 \
	ClassName& operator=(const ClassName&) = default

#define GET_SINGLE(className) className::GetInst()
#define fDT Time::GetDT()
#define fUNDT Time::GetUnscaledDT();
#define GET_KEY(key) Input::GetKey(key)
#define GET_KEYUP(key) Input::GetKeyUp(key)
#define GET_KEYDOWN(key) Input::GetKeyDown(key)
#define GET_MOUSEPOS Input::GetMousePos()
#define GET_WHEEL Input::GetWheel()

//constexpr int WINDOW_WIDTH = 1280;
//constexpr int WINDOW_HEIGHT = 720;

constexpr int TILE = 32;
constexpr int WINDOW_WIDTH = TILE * 40;
constexpr int WINDOW_HEIGHT = WINDOW_WIDTH * 9 / 16;
constexpr int SCALE = 1;
constexpr float FIXED_DT = 1.f / 60.f;

#define GAME_TITLE L"SlimeSlayer"
//inline const wchar_t* GAME_TITLE = L"Game Name";

constexpr int SUB_WIDTH = 300;
constexpr int SUB_GAP = 100;
constexpr int MAIN_OFFSET = SUB_WIDTH + SUB_GAP;

