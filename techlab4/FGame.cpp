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


    //  폰트 데이터(.fnt) ( 상대적 주소로 ) 로드
    

    if (!Font.LoadFromFile(
        "./Resource/Text/TestFont.fnt"))
    {
        return false;
    }

    // TextRenderer 초기화
   

    if (!TextRenderer.Initialize(
        device,
        deviceContext,
        1600.f,
        900.f))
    {
        return false;
    }

    // 글자 모양이 있는 파일 로드
    

    if (!TextRenderer.LoadFontTexture(
        device,
        L"./Resource/Text/TestFont_0.tga"))
    {
        return false;
    }
    ///////////////////////////
    if (!TextBuffer.Create(
        device,
        Font,
        "Hello, World!",
        -200.0f,
        100.0f))
    {
        return false;
    }

/////////////////////////////////
    return true;
}
void FGame::Render(
    ID3D11DeviceContext* deviceContext)
{
    TextRenderer.Render(
        deviceContext,
        TextBuffer
    );
}