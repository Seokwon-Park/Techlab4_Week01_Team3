#pragma once

#include <d3d11.h>

class RectBuffer;

class RectRender
{
public:
    RectRender();
    ~RectRender();

    // 셰이더, 투영 버퍼, 블렌드 상태 생성
    bool Initialize(
        ID3D11Device* device,
        ID3D11DeviceContext* context,
        float screenWidth,
        float screenHeight
    );

    // 화면 크기가 바뀌었을 때 투영행렬 갱신
    void UpdateProjection(
        ID3D11DeviceContext* context,
        float screenWidth,
        float screenHeight
    );

    // RectBuffer 렌더링
    void Render(
        ID3D11DeviceContext* context,
        const RectBuffer& rectBuffer
    );

    void Release();

private:
    bool CreateShaders(
        ID3D11Device* device
    );

    bool CreateBlendState(
        ID3D11Device* device
    );

private:
    ID3D11VertexShader* VertexShader;
    ID3D11PixelShader* PixelShader;
    ID3D11InputLayout* InputLayout;

    ID3D11Buffer* ProjectionBuffer;

    ID3D11BlendState* BlendState;
};