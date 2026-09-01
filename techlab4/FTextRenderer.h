#pragma once
#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include "FTextBuffer.h"


class FTextRenderer
{
public:

    FTextRenderer();
    ~FTextRenderer();


    bool Initialize(
        ID3D11Device* device,
        float screenWidth,
        float screenHeight
    );


    void Release();


    void UpdateProjection(
        ID3D11DeviceContext* context,
        float screenWidth,
        float screenHeight
    );


    void BindProjection(
        ID3D11DeviceContext* context
    );


    void Render(
        ID3D11DeviceContext* context,
        const FTextBuffer& textBuffer
    );


private:

    ID3D11Buffer* ProjectionBuffer;

    DirectX::XMMATRIX ProjectionMatrix;

    ID3D11VertexShader* TextVertexShader;
    ID3D11PixelShader* TextPixelShader;
    ID3D11InputLayout* TextInputLayout;

    // Texture Sampler
    ID3D11SamplerState* SamplerState;


    // 글자 배경 투명 처리
    ID3D11BlendState* BlendState;

    bool CreateShaders(
        ID3D11Device* device
    );
};