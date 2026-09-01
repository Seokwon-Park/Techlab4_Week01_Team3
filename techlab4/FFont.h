#pragma once
#include <string>



struct FontInfo
{
    int x, y, width, height;      // 아틀라스 내 위치/크기
    int xoffset, yoffset, xadvance;
};

class FFont
{
public:
    FFont();

    bool LoadFromFile(const std::string& path);
    const FontInfo* GetFont(int charId) const;
    int GetKerning(int first, int second) const;

};