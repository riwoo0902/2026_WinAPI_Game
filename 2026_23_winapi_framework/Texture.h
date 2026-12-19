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
    // 흑백 복사본을 만든다. 필요한 그림에만 부르고, 이미 만들었으면 다시 만들지 않는다
    void MakeGray();
public:
    HDC GetTextureDC() const { return m_hDC; }
    int GetWidth() const { return m_bitInfo.bmWidth; }
    int GetHeight() const { return m_bitInfo.bmHeight; }
    HBITMAP GetMask() const { return m_hMaskBit; }
    HDC GetTextureDC(bool flipX) const { return flipX ? m_hFlipDC : m_hDC; }
    HDC GetGrayDC() const { return m_hGrayDC; }   // MakeGray를 부르기 전에는 nullptr
private:
    void CreateMask();
    void CreateFlipped();
private:
    HBITMAP m_hFlipBit = nullptr;   // 좌우 거울 도화지
    HDC     m_hFlipDC = nullptr;
    HBITMAP m_hGrayBit = nullptr;   // 흑백 도화지 (MakeGray를 부른 그림만 생긴다)
    HDC     m_hGrayDC = nullptr;
    HBITMAP m_hMaskBit = nullptr;
    HBITMAP m_hBit = nullptr;
    HDC        m_hDC = nullptr;
    BITMAP m_bitInfo = {};
};

