#pragma once
#include "Object.h"
class Enemy :
    public Object
{
public:
    Enemy();

public:
    void Update() override;
    void Render(HDC hdc) override;
    void SetDormation(Object* formation, Vector2 offset)
    {
        m_formation = formation;
        m_offset = offset;
        SetPos(formation->GetPos() + offset);
    }
    void OnCollisionEnter(Collider* other) override;
private:
    Object* m_formation;
    Vector2 m_offset;

};

