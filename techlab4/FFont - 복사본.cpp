#include "FFont.h"


#include <fstream>
#include <sstream>
#include <iostream>


FFont::FFont()
    : TextureWidth(0)
    , TextureHeight(0)
{
}


// key=value 형태에서 value만 가져오는 함수
static int GetValue(const std::string& token)
{
    size_t equalPos = token.find('=');

    if (equalPos == std::string::npos)
    {
        return 0;
    }

    std::string value = token.substr(equalPos + 1);

    return std::stoi(value);
}


// BMFont .fnt 파일 읽기

bool FFont::LoadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cout << "Font file open failed: "
            << filePath << std::endl;

        return false;
    }


    Fonts.clear();

    std::string line;


    while (std::getline(file, line))
    {

        if (line.rfind("common ", 0) == 0)
        {
            std::stringstream ss(line);

            std::string token;

            while (ss >> token)
            {
                if (token.rfind("scaleW=", 0) == 0)
                {
                    TextureWidth = GetValue(token);
                }

                else if (token.rfind("scaleH=", 0) == 0)
                {
                    TextureHeight = GetValue(token);
                }
            }
        }


        else if (line.rfind("char ", 0) == 0)
        {
            std::stringstream ss(line);

            std::string token;

            FFontCharacter character;


            while (ss >> token)
            {
                if (token.rfind("id=", 0) == 0)
                {
                    character.Id = GetValue(token);
                }

                else if (token.rfind("x=", 0) == 0)
                {
                    character.X = GetValue(token);
                }

                else if (token.rfind("y=", 0) == 0)
                {
                    character.Y = GetValue(token);
                }

                else if (token.rfind("width=", 0) == 0)
                {
                    character.Width = GetValue(token);
                }

                else if (token.rfind("height=", 0) == 0)
                {
                    character.Height = GetValue(token);
                }

                else if (token.rfind("xoffset=", 0) == 0)
                {
                    character.XOffset = GetValue(token);
                }

                else if (token.rfind("yoffset=", 0) == 0)
                {
                    character.YOffset = GetValue(token);
                }

                else if (token.rfind("xadvance=", 0) == 0)
                {
                    character.XAdvance = GetValue(token);
                }
            }


            // id를 Key로 문자 정보 저장
            Fonts[character.Id] = character;
        }
    }


    file.close();


    // 이미지 크기를 제대로 읽었는지 확인
    if (TextureWidth <= 0 || TextureHeight <= 0)
    {
        std::cout << "Invalid Font Texture Size"
            << std::endl;

        return false;
    }


    std::cout
        << "Font Loaded"
        << " Width: " << TextureWidth
        << " Height: " << TextureHeight
        << " Characters: " << Fonts.size()
        << std::endl;


    return true;
}


// 해당 글자가 존재하는지

bool FFont::HasCharacter(int charId) const
{
    return Fonts.find(charId) != Fonts.end();
}

// 글자 정보 가져오기

const FFontCharacter* FFont::GetCharacter(int charId) const
{
    auto it = Fonts.find(charId);


    if (it == Fonts.end())
    {
        return nullptr;
    }


    return &it->second;
}


// UV 계산

FUVRect FFont::GetUV(int charId) const
{
    FUVRect uv;


    // 해당 문자 찾기
    auto it = Fonts.find(charId);


    // 문자가 없다면
    if (it == Fonts.end())
    {
        return uv;
    }


    // 텍스처 크기가 이상하다면
    if (TextureWidth <= 0 || TextureHeight <= 0)
    {
        return uv;
    }


    const FFontCharacter& info = it->second;


    // 왼쪽 위
    uv.U0 =
        static_cast<float>(info.X)
        /
        static_cast<float>(TextureWidth);


    uv.V0 =
        static_cast<float>(info.Y)
        /
        static_cast<float>(TextureHeight);


    // 오른쪽 아래
    uv.U1 =
        static_cast<float>(info.X + info.Width)
        /
        static_cast<float>(TextureWidth);


    uv.V1 =
        static_cast<float>(info.Y + info.Height)
        /
        static_cast<float>(TextureHeight);


    return uv;
}


// Texture Width

int FFont::GetTextureWidth() const
{
    return TextureWidth;
}

// Texture Height

int FFont::GetTextureHeight() const
{
    return TextureHeight;
}

void FFont::BuildCharacterQuad(
    FFontVertex* vertices,
    int charId,
    float drawX,
    float drawY) const
{
    const FFontCharacter* info = GetCharacter(charId);

    if (info == nullptr)
    {
        return;
    }

    FUVRect uv = GetUV(charId);

   /* float left =
        drawX + static_cast<float>(info->X);

    float top =
        drawY - static_cast<float>(info->Y);

    float right =
        left + static_cast<float>(info->Width);

    float bottom =
        top - static_cast<float>(info->Height);*/


    float left =
        drawX;

    float top =
        drawY;

    float right =
        left + static_cast<float>(info->Width);

    float bottom =
        top - static_cast<float>(info->Height);


    //  왼쪽 위
    vertices[0].Position =
        DirectX::XMFLOAT3(left, top, 0.0f);

    vertices[0].UV =
        DirectX::XMFLOAT2(uv.U0, uv.V0);


    // 오른쪽 위
    vertices[1].Position =
        DirectX::XMFLOAT3(right, top, 0.0f);

    vertices[1].UV =
        DirectX::XMFLOAT2(uv.U1, uv.V0);


    // 왼쪽 아래
    vertices[2].Position =
        DirectX::XMFLOAT3(left, bottom, 0.0f);

    vertices[2].UV =
        DirectX::XMFLOAT2(uv.U0, uv.V1);


    // 오른쪽 아래
    vertices[3].Position =
        DirectX::XMFLOAT3(right, bottom, 0.0f);

    vertices[3].UV =
        DirectX::XMFLOAT2(uv.U1, uv.V1);
}

void FFont::BuildTextMesh(
    const std::string& text,
    float drawX,
    float drawY,
    std::vector<FFontVertex>& vertices,
    std::vector<uint32_t>& indices) const
{
    // 이전 데이터 제거
    vertices.clear();
    indices.clear();


    float currentX = drawX;


    for (char c : text)
    {
        int charId =
            static_cast<unsigned char>(c);

        // 공백 처리

        if (c == ' ')
        {
            currentX += 5.0f;
            continue;
        }

        const FFontCharacter* info =
            GetCharacter(charId);

        if (info == nullptr)
        {
            continue;
        }

        // 현재 글자가 시작할 정점 번호
        uint32_t baseVertex =
            static_cast<uint32_t>(
                vertices.size()
                );
        // 글자 하나가 들어갈 정점 4개 확보


        vertices.resize(
            vertices.size() + 4
        );

        // 기존 함수로 사각형 정점 생성

        BuildCharacterQuad(
            &vertices[baseVertex],
            charId,
            currentX,
            drawY
        );


        // 인덱스 6개 생성
        indices.push_back(baseVertex + 0);
        indices.push_back(baseVertex + 1);
        indices.push_back(baseVertex + 2);

        indices.push_back(baseVertex + 2);
        indices.push_back(baseVertex + 1);
        indices.push_back(baseVertex + 3);


        // 다음 글자가 시작될 X 위치

        currentX += static_cast<float>(info->XAdvance);
    }
}

