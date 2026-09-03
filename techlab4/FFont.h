#pragma once
#include <d3d11.h>
#include <string>
#include <unordered_map>
#include <DirectXMath.h>
#include <vector>
#include <cstdint>


// 한 글자의 정보
struct FFontCharacter
{
    int Id = 0;

    int X = 0;
    int Y = 0;

    int Width = 0;
    int Height = 0;

    int XOffset = 0;
    int YOffset = 0;

    int XAdvance = 0;
	int PAGE = 0;
};

//draw 구간의 구조체 
struct FFontDrawBatch
{
    int Page = 0;
    uint32_t StartIndex = 0;
    uint32_t IndexCount = 0;
};


struct FFontVertex
{
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT2 UV;

};


// UV 영역
struct FUVRect
{
    float U0 = 0.0f;
    float V0 = 0.0f;

    float U1 = 0.0f;
    float V1 = 0.0f;
};




class FFont
{
public:

    FFont();

    // .fnt 파일 읽기
    bool LoadFromFile(const std::string& filePath);

    // 해당 글자가 존재하는지 확인
    bool HasCharacter(int charId) const;

    // 글자 정보 가져오기
    const FFontCharacter* GetCharacter(int charId) const;

    // 글자의 UV 계산
    FUVRect GetUV(int charId) const;

    // 폰트 이미지 크기
    int GetTextureWidth() const;
    int GetTextureHeight() const;
    int GetPageCount() const;

    void BuildCharacterQuad(FFontVertex* vertices, int charId, float drawX, float drawY) const;

    void BuildTextMesh(const std::wstring& text, float drawX, float drawY, std::vector<FFontVertex>& vertices, std::vector<uint32_t>& indices, std::vector<FFontDrawBatch>& batches) const;

    

private:

    // 문자 정보
    std::unordered_map<int, FFontCharacter> Fonts;

    // BMFont 이미지 크기
    int TextureWidth;
    int TextureHeight;
	int PageCount = 0;
	
};

