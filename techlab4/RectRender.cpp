#include "RectRender.h"
#include "RectBuffer.h"

#include <DirectXMath.h>
#include <d3dcompiler.h>
#include <cstring>

#pragma comment(lib, "d3dcompiler.lib")

RectRender::RectRender()
    : VertexShader(nullptr)
    , PixelShader(nullptr)
    , InputLayout(nullptr)
    , ProjectionBuffer(nullptr)
    , BlendState(nullptr)
{
}

RectRender::~RectRender()
{
    Release();
}

bool RectRender::Initialize(
    ID3D11Device* device,
    ID3D11DeviceContext* context,
    float screenWidth,
    float screenHeight)
{
    if (device == nullptr ||
        context == nullptr)
    {
        return false;
    }

    // 기존 리소스가 있다면 제거
    Release();

    // Projection 상수 버퍼 생성
    D3D11_BUFFER_DESC projectionDesc{};

    projectionDesc.Usage =
        D3D11_USAGE_DYNAMIC;

    projectionDesc.ByteWidth =
        sizeof(DirectX::XMMATRIX);

    projectionDesc.BindFlags =
        D3D11_BIND_CONSTANT_BUFFER;

    projectionDesc.CPUAccessFlags =
        D3D11_CPU_ACCESS_WRITE;

    HRESULT hr =
        device->CreateBuffer(
            &projectionDesc,
            nullptr,
            &ProjectionBuffer
        );

    if (FAILED(hr))
    {
        Release();
        return false;
    }

    if (!CreateShaders(device))
    {
        Release();
        return false;
    }

    if (!CreateBlendState(device))
    {
        Release();
        return false;
    }

    UpdateProjection(
        context,
        screenWidth,
        screenHeight
    );

    return true;
}

bool RectRender::CreateShaders(
    ID3D11Device* device)
{
    if (device == nullptr)
    {
        return false;
    }

    ID3DBlob* vertexBlob = nullptr;
    ID3DBlob* pixelBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;

    // Vertex Shader 컴파일
    HRESULT hr =
        D3DCompileFromFile(
            L"RectShader.hlsl",
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            "mainVS",
            "vs_5_0",
            0,
            0,
            &vertexBlob,
            &errorBlob
        );

    if (FAILED(hr))
    {
        if (errorBlob != nullptr)
        {
            OutputDebugStringA(
                static_cast<const char*>(
                    errorBlob->GetBufferPointer()
                    )
            );

            errorBlob->Release();
        }

        return false;
    }

    if (errorBlob != nullptr)
    {
        errorBlob->Release();
        errorBlob = nullptr;
    }

    // Pixel Shader 컴파일
    hr =
        D3DCompileFromFile(
            L"RectShader.hlsl",
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            "mainPS",
            "ps_5_0",
            0,
            0,
            &pixelBlob,
            &errorBlob
        );

    if (FAILED(hr))
    {
        if (errorBlob != nullptr)
        {
            OutputDebugStringA(
                static_cast<const char*>(
                    errorBlob->GetBufferPointer()
                    )
            );

            errorBlob->Release();
        }

        vertexBlob->Release();

        return false;
    }

    if (errorBlob != nullptr)
    {
        errorBlob->Release();
        errorBlob = nullptr;
    }

    // Vertex Shader 생성
    hr =
        device->CreateVertexShader(
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            nullptr,
            &VertexShader
        );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();

        return false;
    }

    // Pixel Shader 생성
    hr =
        device->CreatePixelShader(
            pixelBlob->GetBufferPointer(),
            pixelBlob->GetBufferSize(),
            nullptr,
            &PixelShader
        );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();

        return false;
    }

    // FRectVertex 구조와 일치해야 함
    D3D11_INPUT_ELEMENT_DESC layout[2]{};

    // Position
    layout[0].SemanticName =
        "POSITION";

    layout[0].SemanticIndex =
        0;

    layout[0].Format =
        DXGI_FORMAT_R32G32B32_FLOAT;

    layout[0].InputSlot =
        0;

    layout[0].AlignedByteOffset =
        0;

    layout[0].InputSlotClass =
        D3D11_INPUT_PER_VERTEX_DATA;

    layout[0].InstanceDataStepRate =
        0;

    // Color
    layout[1].SemanticName =
        "COLOR";

    layout[1].SemanticIndex =
        0;

    layout[1].Format =
        DXGI_FORMAT_R32G32B32A32_FLOAT;

    layout[1].InputSlot =
        0;

    layout[1].AlignedByteOffset =
        D3D11_APPEND_ALIGNED_ELEMENT;

    layout[1].InputSlotClass =
        D3D11_INPUT_PER_VERTEX_DATA;

    layout[1].InstanceDataStepRate =
        0;

    hr =
        device->CreateInputLayout(
            layout,
            2,
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            &InputLayout
        );

    vertexBlob->Release();
    pixelBlob->Release();

    return SUCCEEDED(hr);
}

bool RectRender::CreateBlendState(
    ID3D11Device* device)
{
    if (device == nullptr)
    {
        return false;
    }

    D3D11_BLEND_DESC blendDesc{};

    blendDesc.RenderTarget[0].BlendEnable =
        TRUE;

    blendDesc.RenderTarget[0].SrcBlend =
        D3D11_BLEND_SRC_ALPHA;

    blendDesc.RenderTarget[0].DestBlend =
        D3D11_BLEND_INV_SRC_ALPHA;

    blendDesc.RenderTarget[0].BlendOp =
        D3D11_BLEND_OP_ADD;

    blendDesc.RenderTarget[0].SrcBlendAlpha =
        D3D11_BLEND_ONE;

    blendDesc.RenderTarget[0].DestBlendAlpha =
        D3D11_BLEND_ZERO;

    blendDesc.RenderTarget[0].BlendOpAlpha =
        D3D11_BLEND_OP_ADD;

    blendDesc.RenderTarget[0].RenderTargetWriteMask =
        D3D11_COLOR_WRITE_ENABLE_ALL;

    HRESULT hr =
        device->CreateBlendState(
            &blendDesc,
            &BlendState
        );

    return SUCCEEDED(hr);
}

void RectRender::UpdateProjection(
    ID3D11DeviceContext* context,
    float screenWidth,
    float screenHeight)
{
    if (context == nullptr ||
        ProjectionBuffer == nullptr ||
        screenWidth <= 0.0f ||
        screenHeight <= 0.0f)
    {
        return;
    }

    const float halfWidth =
        screenWidth * 0.5f;

    const float halfHeight =
        screenHeight * 0.5f;

    // 기존 텍스트와 같은 중앙 원점 좌표계
    DirectX::XMMATRIX projection =
        DirectX::XMMatrixOrthographicOffCenterLH(
            -halfWidth,
            halfWidth,
            -halfHeight,
            halfHeight,
            0.0f,
            1.0f
        );

    projection =
        DirectX::XMMatrixTranspose(projection);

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

    std::memcpy(
        mappedResource.pData,
        &projection,
        sizeof(DirectX::XMMATRIX)
    );

    context->Unmap(
        ProjectionBuffer,
        0
    );
}

void RectRender::Render(
    ID3D11DeviceContext* context,
    const RectBuffer& rectBuffer)
{
    if (context == nullptr ||
        InputLayout == nullptr ||
        VertexShader == nullptr ||
        PixelShader == nullptr ||
        ProjectionBuffer == nullptr ||
        rectBuffer.GetIndexCount() == 0)
    {
        return;
    }

    // RectBuffer의 Vertex/Index Buffer 연결
    rectBuffer.Bind(context);

    context->IASetInputLayout(
        InputLayout
    );

    // Vertex Shader 연결
    context->VSSetShader(
        VertexShader,
        nullptr,
        0
    );

    context->VSSetConstantBuffers(
        0,
        1,
        &ProjectionBuffer
    );

    // Pixel Shader 연결
    context->PSSetShader(
        PixelShader,
        nullptr,
        0
    );

    // 사각형은 텍스처를 사용하지 않음
    ID3D11ShaderResourceView* nullTexture =
        nullptr;

    context->PSSetShaderResources(
        0,
        1,
        &nullTexture
    );

    float blendFactor[4] =
    {
        0.0f,
        0.0f,
        0.0f,
        0.0f
    };

    context->OMSetBlendState(
        BlendState,
        blendFactor,
        0xffffffff
    );

    context->DrawIndexed(
        rectBuffer.GetIndexCount(),
        0,
        0
    );

    context->OMSetBlendState(
        nullptr,
        nullptr,
        0xffffffff
    );
}

void RectRender::Release()
{
    if (BlendState != nullptr)
    {
        BlendState->Release();
        BlendState = nullptr;
    }

    if (ProjectionBuffer != nullptr)
    {
        ProjectionBuffer->Release();
        ProjectionBuffer = nullptr;
    }

    if (InputLayout != nullptr)
    {
        InputLayout->Release();
        InputLayout = nullptr;
    }

    if (PixelShader != nullptr)
    {
        PixelShader->Release();
        PixelShader = nullptr;
    }

    if (VertexShader != nullptr)
    {
        VertexShader->Release();
        VertexShader = nullptr;
    }
}