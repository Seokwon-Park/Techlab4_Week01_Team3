#include "FGame.h"


bool FGame::Initialize(
    ID3D11Device* device,
    ID3D11DeviceContext* deviceContext)
{
    if (device == nullptr ||
        deviceContext == nullptr)
    {
        return false;
    }


    // 1. 폰트 데이터(.fnt) 로드
    

    if (!Font.LoadFromFile(
        "C:/Users/JUNGLE/techlab4_week01_team3/techlab4/Resource/Text/TestFont.fnt"))
    {
        return false;
    }

    // 2. TextRenderer 초기화
   

    if (!TextRenderer.Initialize(
        device,
        deviceContext,
        1024.0f,
        1024.0f))
    {
        return false;
    }

    // 3. Font Texture 로드
    

    if (!TextRenderer.LoadFontTexture(
        device,
        L"C:/Users/JUNGLE/techlab4_week01_team3/techlab4/Resource/Text/TestFont.tga"))
    {
        return false;
    }


    return true;
}