#pragma once
#include "Object.h"
class TestEnemy :
    public Object
{
public:
    TestEnemy();
    ~TestEnemy() override;
    void Render(HDC hdc) override;
};
