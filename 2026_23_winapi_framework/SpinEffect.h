#pragma once
#include "Object.h"

class Animator;
class Texture;
class SpinEffect :
    public Object
{
public:
    SpinEffect();
    void Render(HDC hdc) override;
private:
    Animator* m_animator;
    Texture* m_fillTex = nullptr;
};
