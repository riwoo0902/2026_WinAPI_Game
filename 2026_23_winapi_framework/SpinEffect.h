#pragma once
#include "Object.h"

class Animator;
class SpinEffect :
    public Object
{
public:
    SpinEffect();
private:
    Animator* m_animator;
};
