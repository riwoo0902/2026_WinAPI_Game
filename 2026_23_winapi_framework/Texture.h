#pragma once
class Texture
{
public:
    Texture() = default;
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator = (const Texture&) = delete;
public:
    void Load(const wstring& filePath);
public:
    HDC GetTextureDC() const { return m_hDC; }
    int GetWidth() const { return m_bitInfo.bmWidth; }
    int GetHeight() const { return m_bitInfo.bmHeight; }
    HBITMAP GetMask() const { return m_hMaskBit; }
    HDC GetTextureDC(bool flipX) const { return flipX ? m_hFlipDC : m_hDC; }
private:
    void CreateMask();
    void CreateFlipped();
private:
    HBITMAP m_hFlipBit = nullptr;   // 좌우 거울 도화지
    HDC     m_hFlipDC = nullptr;
    HBITMAP m_hMaskBit = nullptr;
    HBITMAP m_hBit = nullptr;
    HDC        m_hDC = nullptr;
    BITMAP m_bitInfo = {};
};

