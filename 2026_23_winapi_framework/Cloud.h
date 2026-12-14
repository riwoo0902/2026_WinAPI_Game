#pragma once
#include "Object.h"
#include "IUIObject.h"

class Texture;
class Cloud :
    public Object, public IUIObject
{
public:
    Cloud();
    void Update() override;
    void Render(HDC hdc) override;
public:
    void SetSpeed(float speed) { m_speed = speed; }
private:
    Texture* m_tex = nullptr;
    float m_speed = 20.f;
};
