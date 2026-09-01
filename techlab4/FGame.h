#pragma once

#include <d3d11.h>

#include "FFont.h"
#include "FTextRenderer.h"
#include "FTextBuffer.h"


class FGame
{
public:

    FGame() = default;
    ~FGame() = default;


    bool Initialize(
        ID3D11Device* device,
        ID3D11DeviceContext* deviceContext
    );

    void Render(
        ID3D11DeviceContext* deviceContext
    );

private:

    // 폰트 데이터
    FFont Font;

    // 텍스트 렌더러
    FTextRenderer TextRenderer;

    // 나중에 실제 문자열을 담을 버퍼
    FTextBuffer TextBuffer;
};