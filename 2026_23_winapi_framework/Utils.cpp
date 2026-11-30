#include "pch.h"
#include "Texture.h"
#include "Core.h"
#include "ResourceManager.h"

namespace Utils
{
    void DrawTexture(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size)
    {
        if (tex == nullptr)
            return;
        RECT rt = Utils::MakeRect(pos, size);
        ::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
            tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(), RGB(255, 0, 255));

    }
    void DrawTextureRotated(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, float deg)
    {
        if (tex == nullptr)
            return;

        if (deg == 0.f)
        {
            DrawTexture(hdc, tex, pos, size);
            return;
        }

        float rad = DegToRad(deg);
        Vector2 half = size / 2.f;

        Vector2 lt = pos + Vector2{ -half.x, -half.y }.Rotated(rad);
        Vector2 lb = pos + Vector2{ half.x, -half.y }.Rotated(rad);
        Vector2 rt = pos + Vector2{ -half.x, half.y }.Rotated(rad);

        POINT points[] = {
            {(LONG)lt.x, (LONG)lt.y},
            {(LONG)rt.x, (LONG)rt.y},
            {(LONG)lb.x, (LONG)lb.y}
        };

        // 秦搬规过 1
        if (points[0].y == points[1].y && points[0].x == points[2].x)
            points[2].x += 1;

        ::PlgBlt(hdc, points,
            tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight()
            , tex->GetMask(), 0, 0);

        // 秦搬规过 2
        /*HDC temp = GET_SINGLE(Core)->GetTempDC();
        RECT r = MakeRect(pos, size);
        int w = r.right - r.left;
        int h = r.bottom - r.top;
        HBRUSH magenta = ::CreateSolidBrush(RGB(255, 0, 255));
        HBRUSH oldBrush = (HBRUSH)::SelectObject(temp, magenta);
        ::PatBlt(temp, r.left, r.top, w, h, PATCOPY);
        ::PlgBlt(temp, points, tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(),
            nullptr, 0, 0);
        ::TransparentBlt(hdc, r.left, r.top, w, h,
            temp, r.left, r.top, w, h, RGB(255, 0, 255));
        ::DeleteObject(magenta);*/


    }

    void DrawAlpha(HDC hdc, Vec2 pos, Vec2 size, COLORREF color, BYTE alpha)
    {
        HDC alphaDC = GET_SINGLE(Core)->GetAlphaDC();
        ::SetPixel(alphaDC, 0, 0, color);
        RECT rt = Utils::MakeRect(pos, size);

        int width = rt.right - rt.left;
        int height = rt.bottom - rt.top;
        
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, alpha, 0 };

        ::AlphaBlend(hdc, rt.left, rt.top, width, height,
            alphaDC, 0, 0, 1, 1, bf);

    }

    void DrawTextureAlpha(HDC hdc, const Texture* tex, Vec2 pos, Vec2 size, BYTE alpha)
    {
        if (tex == nullptr) {
            return;
        }
        HDC temp = GET_SINGLE(Core)->GetTempDC();
        RECT rt = Utils::MakeRect(pos, size);

        int width = rt.right - rt.left;
        int height = rt.bottom - rt.top;

        ::BitBlt(temp, 0, 0, width, height,
            hdc, rt.left, rt.top, SRCCOPY);

        ::TransparentBlt(temp, 0, 0, width, height, tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(), RGB(255, 0, 255));
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, alpha, 0 };
        ::AlphaBlend(hdc, rt.left, rt.top, width, height, temp, 0, 0, width, height, bf);
    }

}