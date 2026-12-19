#pragma once
#include "Object.h"
#include "IUIObject.h"

class Texture;

// 소리 종류. 숫자(0, 1)를 배열의 칸 번호로 쓴다
enum class VolumeType
{
    BGM,   // 배경음악
    SFX,   // 효과음
    END
};

// 타이틀 화면의 소리 크기 한 줄 (이름 그림 + 눈금 10칸)
// 양옆의 -, + 버튼은 씬에서 따로 만들고, 눌리면 여기의 Change를 부른다
class VolumeUI :
    public Object, public IUIObject
{
public:
    VolumeUI();
    void Render(HDC hdc) override;
public:
    void SetType(VolumeType type);
    void Change(int delta);   // 한 칸 올리거나(+1) 내린다(-1)
public:
    // 지금 단계를 실제 소리 크기로 넣는다. 씬이 시작할 때도 부른다
    static void Apply(VolumeType type);
private:
    VolumeType m_type = VolumeType::BGM;
    Texture* m_labelTex = nullptr;   // "BGM" 또는 "SFX" 글씨
    Texture* m_onTex = nullptr;      // 켜진 눈금
    Texture* m_offTex = nullptr;     // 꺼진 눈금
private:
    // 소리 단계 (0 ~ 10). static이라 씬이 바뀌어 이 오브젝트가 사라져도 값이 남는다
    static int s_levels[(int)VolumeType::END];
};
