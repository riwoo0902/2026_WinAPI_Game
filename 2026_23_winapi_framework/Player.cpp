#include "pch.h"
#include "Player.h"
#include "SceneManager.h"
#include "Scene.h"
#include "Bullet.h"
#include "ResourceManager.h"
#include "BoxCollider.h"
#include "Animator.h"

void Print()
{
    std::cout << "123";
}

Player::Player()
    : m_tex(nullptr)
    , m_fireTimer(0)
{
    m_tex = GET_SINGLE(ResourceManager)->GetTexture(L"Player_walk");
    /*if (m_tex != nullptr)
        SetSize({ m_tex->GetWidth(), m_tex->GetHeight() });*/
    AddComponent<BoxCollider>();
    m_animator = AddComponent<Animator>();
    m_animator->AddAnimation(L"Walk", L"Player_walk",
        { 0, 0, }, { 32, 32 }, { 32,0 }, 6, 0.1);
    m_animator->Play(L"Walk");
    SetSize(m_animator->GetFrameSize());
    
    handle = EventBus::Subscribe(L"Player Print", Print);
}

Player::~Player()
{
    EventBus::UnSubscribe(L"Player Print", handle);
}

void Player::Render(HDC hdc)
{
    //Utils::DrawTextureAlpha(hdc, m_tex, GetPos(), GetSize(), 128);


    //Utils::DrawTextureRotated(hdc, m_tex, GetPos(), GetSize(), m_angle);

    //Utils::DrawTexture(hdc, m_tex, GetPos(), GetSize());

    //RECT rt = Utils::MakeRect(GetPos(), GetSize());
    ///*::BitBlt(hdc, rt.left, rt.top, m_tex->GetWidth(), m_tex->GetHeight(),
    //    m_tex->GetTextureDC(), 0, 0, SRCCOPY);*/

    //int width = rt.right - rt.left;
    //int height = rt.bottom - rt.top;
    //::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
    //    m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), RGB(255,0,255));

    ///*::StretchBlt(hdc, rt.left, rt.top, width, height,
    //    m_tex->GetTextureDC(), 0, 0, m_tex->GetWidth(), m_tex->GetHeight(), SRCCOPY);*/

}

void Player::Update()
{
    if (GET_KEY(Key::LEFT)) m_animator->SetFlipX(true);
    if (GET_KEY(Key::RIGHT)) m_animator->SetFlipX(false);

    if (GET_KEY(Key::Q))
        Rotate(-90.f * fDT);
    if (GET_KEY(Key::E))
        Rotate(90.f * fDT);

    if(GET_KEY(Key::LEFT))
        Translate({ -100.f * fDT, 0 });
    if (GET_KEY(Key::RIGHT))
        Translate({ 100.f * fDT, 0 });
    if (GET_KEY(Key::UP))
        Translate({ 0,-100.f * fDT });
    if (GET_KEY(Key::DOWN))
        Translate({ 0,100.f * fDT });

    if (GET_KEYDOWN(Key::Z))
        Scale(0.5f);

    if (GET_KEY(Key::F))
        Scale(std::pow(2.f,fDT));

    constexpr float FIRE_INTERVAL = 0.1f;
    if (m_fireTimer >= 0.f)
        m_fireTimer -= fDT;
    if (GET_KEY(Key::SPACE) && m_fireTimer <= 0.f)
    {
        m_fireTimer += FIRE_INTERVAL;
        Fire();
    }
        
};

void Player::Fire()
{
    Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
    Bullet* bullet = scene->AddObject<Bullet>(Layer::PlayerBullet);
    bullet->SetSize({ 10.f,20.f });
    bullet->SetPos(GetPos() - Vector2{0.f, GetSize().y / 2});
    static float angle = 0.f;
    bullet->SetVelocity(Vector2::FromAngle(DegToRad(angle)) * 500.f);
    angle += 10.f;
}
