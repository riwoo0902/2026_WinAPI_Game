#pragma once
#include "Object.h"

class Texture; class Animator;
class Player :
    public Object
{
public:
    Player();
    ~Player() override;
    void Update() override;
    void Render(HDC hdc) override;

private:
    void Fire();
    float m_fireTimer;
    Texture* m_tex;
    Animator* m_animator;
private:
    EventHandle handle;
};

