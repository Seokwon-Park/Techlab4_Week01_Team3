#include "FTextRenderer.h"

#include <cstring>


FTextRenderer::FTextRenderer()
   : ProjectionBuffer(nullptr)
    , TextVertexShader(nullptr)
    , TextPixelShader(nullptr)
    , TextInputLayout(nullptr)
    , SamplerState(nullptr)
    , BlendState(nullptr)
{
}


FTextRenderer::~FTextRenderer()
{
    Release();
}

bool FTextRenderer::Initialize(
    ID3D11Device* device,
    float screenWidth,
    float screenHeight)
{
    if (device == nullptr)
    {
        return false;
    }


    D3D11_BUFFER_DESC bufferDesc{};

    bufferDesc.Usage =
        D3D11_USAGE_DYNAMIC;

    bufferDesc.ByteWidth =
        sizeof(DirectX::XMMATRIX);

    bufferDesc.BindFlags =
        D3D11_BIND_CONSTANT_BUFFER;

    bufferDesc.CPUAccessFlags =
        D3D11_CPU_ACCESS_WRITE;


    HRESULT hr =
        device->CreateBuffer(
            &bufferDesc,
            nullptr,
            &ProjectionBuffer
        );


    if (FAILED(hr))
    {
        return false;
    }


    // CPU에 사용할 기본 Projection 생성
    float halfWidth =
        screenWidth / 2.0f;

    float halfHeight =
        screenHeight / 2.0f;


    DirectX::XMMATRIX ortho =
        DirectX::XMMatrixOrthographicOffCenterLH(
            -halfWidth,
            halfWidth,
            -halfHeight,
            halfHeight,
            0.0f,
            1.0f
        );


    ProjectionMatrix =
        DirectX::XMMatrixTranspose(
            ortho
        );


    return true;
}

void FTextRenderer::UpdateProjection(
    ID3D11DeviceContext* context,
    float screenWidth,
    float screenHeight)
{
    if (context == nullptr ||
        ProjectionBuffer == nullptr)
    {
        return;
    }


    float halfWidth =
        screenWidth / 2.0f;

    float halfHeight =
        screenHeight / 2.0f;


    DirectX::XMMATRIX ortho =
        DirectX::XMMatrixOrthographicOffCenterLH(
            -halfWidth,
            halfWidth,
            -halfHeight,
            halfHeight,
            0.0f,
            1.0f
        );


    ProjectionMatrix =
        DirectX::XMMatrixTranspose(
            ortho
        );


    D3D11_MAPPED_SUBRESOURCE mappedResource{};


    HRESULT hr =
        context->Map(
            ProjectionBuffer,
            0,
            D3D11_MAP_WRITE_DISCARD,
            0,
            &mappedResource
        );


    if (FAILED(hr))
    {
        return;
    }


    memcpy(
        mappedResource.pData,
        &ProjectionMatrix,
        sizeof(DirectX::XMMATRIX)
    );


    context->Unmap(
        ProjectionBuffer,
        0
    );
}

void FTextRenderer::BindProjection(
    ID3D11DeviceContext* context)
{
    if (context == nullptr ||
        ProjectionBuffer == nullptr)
    {
        return;
    }


    context->VSSetConstantBuffers(
        0,
        1,
        &ProjectionBuffer
    );
}

void FTextRenderer::Render(
    ID3D11DeviceContext* context,
    const FTextBuffer& textBuffer)
{
    if (context == nullptr)
    {
        return;
    }


    // 텍스트용 Projection 연결
    BindProjection(context);


    // 텍스트 Vertex / Index Buffer 연결
    textBuffer.Bind(context);


    // 사각형 그리기
    context->DrawIndexed(
        textBuffer.GetIndexCount(),
        0,
        0
    );
}

void FTextRenderer::Release()
{
    if (ProjectionBuffer)
    {
        ProjectionBuffer->Release();
        ProjectionBuffer = nullptr;
    }
}