#pragma once
#include "Object.h"
#include "IUIObject.h"

class Texture;
// 라운드가 시작될 때의 연출
// 화면 가운데를 크게 비추다가 멀어지고, 어두운 판과 "ROUND N" 글씨가 떠 있다가 서서히 사라진다
class RoundIntro :
    public Object, public IUIObject
{
public:
    RoundIntro();
    void Update() override;
    void Render(HDC hdc) override;
public:
    void Play(int round);
    bool IsPlaying() const { return m_isPlaying; }
private:
    float GetZoom() const;
    float GetFade() const;
    void ZoomScreen(HDC hdc, float zoom);
    void DrawRoundText(HDC hdc, BYTE alpha);
    void DrawPart(HDC hdc, Texture* tex, int srcX, int srcWidth, int destX, BYTE alpha);
private:
    Texture* m_textTex = nullptr;    // "ROUND" 글씨
    Texture* m_digitTex = nullptr;   // 숫자 0~9가 가로로 나열된 시트
    int m_round = 1;
    float m_timer = 0.f;
    bool m_isPlaying = false;
};
