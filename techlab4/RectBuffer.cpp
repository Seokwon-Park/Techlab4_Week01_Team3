#include "RectBuffer.h"

#include <cstring>

RectBuffer::RectBuffer()
    : VertexBuffer(nullptr)
    , IndexBuffer(nullptr)
    , IndexCount(0)
{
}

RectBuffer::~RectBuffer()
{
    Release();
}

void RectBuffer::BuildVertices(
    FRectVertex vertices[4],
    float x,
    float y,
    float width,
    float height,
    const DirectX::XMFLOAT4& color) const
{
    const float halfWidth =
        width * 0.5f;

    const float halfHeight =
        height * 0.5f;

    const float left =
        x - halfWidth;

    const float right =
        x + halfWidth;

    const float top =
        y + halfHeight;

    const float bottom =
        y - halfHeight;

    // 기존 글자 Z가 0.0f이므로
    // 배경을 조금 뒤쪽인 0.5f에 배치
    constexpr float backgroundZ = 0.5f;

    // 왼쪽 위
    vertices[0].Position =
        DirectX::XMFLOAT3(
            left,
            top,
            backgroundZ
        );

    vertices[0].Color = color;

    // 오른쪽 위
    vertices[1].Position =
        DirectX::XMFLOAT3(
            right,
            top,
            backgroundZ
        );

    vertices[1].Color = color;

    // 왼쪽 아래
    vertices[2].Position =
        DirectX::XMFLOAT3(
            left,
            bottom,
            backgroundZ
        );

    vertices[2].Color = color;

    // 오른쪽 아래
    vertices[3].Position =
        DirectX::XMFLOAT3(
            right,
            bottom,
            backgroundZ
        );

    vertices[3].Color = color;
}

bool RectBuffer::Create(
    ID3D11Device* device,
    float x,
    float y,
	float z,
    float width,
    float height,
    const DirectX::XMFLOAT4& color)
{
    if (device == nullptr)
    {
        return false;
    }

    if (width <= 0.0f ||
        height <= 0.0f)
    {
        return false;
    }

    // 기존 버퍼 제거
    Release();

    // 사각형 하나에 필요한 정점 4개
    FRectVertex vertices[4];

    BuildVertices(
        vertices,
        x,
        y,
        width,
        height,
        color
    );

    // 삼각형 두 개를 연결하는 인덱스
    const uint32_t indices[6] =
    {
        0, 1, 2,
        2, 1, 3
    };

    // Vertex Buffer 생성

    D3D11_BUFFER_DESC vertexBufferDesc{};

    // 실행 중 크기와 색상을 변경할 수 있도록 Dynamic
    vertexBufferDesc.Usage =
        D3D11_USAGE_DYNAMIC;

    vertexBufferDesc.ByteWidth =
        sizeof(FRectVertex) * 4;

    vertexBufferDesc.BindFlags =
        D3D11_BIND_VERTEX_BUFFER;

    vertexBufferDesc.CPUAccessFlags =
        D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA vertexData{};

    vertexData.pSysMem =
        vertices;

    HRESULT hr =
        device->CreateBuffer(
            &vertexBufferDesc,
            &vertexData,
            &VertexBuffer
        );

    if (FAILED(hr))
    {
        Release();
        return false;
    }
    // Index Buffer 생성

    D3D11_BUFFER_DESC indexBufferDesc{};

    // 인덱스는 항상 0,1,2 / 2,1,3
  
    indexBufferDesc.Usage =
        D3D11_USAGE_DEFAULT;

    indexBufferDesc.ByteWidth =
        sizeof(uint32_t) * 6;

    indexBufferDesc.BindFlags =
        D3D11_BIND_INDEX_BUFFER;

    indexBufferDesc.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA indexData{};

    indexData.pSysMem =
        indices;

    hr =
        device->CreateBuffer(
            &indexBufferDesc,
            &indexData,
            &IndexBuffer
        );

    if (FAILED(hr))
    {
        Release();
        return false;
    }

    IndexCount = 6;

    return true;
}

bool RectBuffer::Update(
    ID3D11DeviceContext* context,
    float x,
    float y,
	float z,
    float width,
    float height,
    const DirectX::XMFLOAT4& color)
{
    if (context == nullptr ||
        VertexBuffer == nullptr)
    {
        return false;
    }

    if (width <= 0.0f ||
        height <= 0.0f)
    {
        return false;
    }

    FRectVertex vertices[4];

    BuildVertices(
        vertices,
        x,
        y,
        width,
        height,
        color
    );

    D3D11_MAPPED_SUBRESOURCE mappedResource{};

    HRESULT hr =
        context->Map(
            VertexBuffer,
            0,
            D3D11_MAP_WRITE_DISCARD,
            0,
            &mappedResource
        );

    if (FAILED(hr))
    {
        return false;
    }

    std::memcpy(
        mappedResource.pData,
        vertices,
        sizeof(vertices)
    );

    context->Unmap(
        VertexBuffer,
        0
    );

    return true;
}

void RectBuffer::Bind(
    ID3D11DeviceContext* context) const
{
    if (context == nullptr ||
        VertexBuffer == nullptr ||
        IndexBuffer == nullptr)
    {
        return;
    }

    UINT stride =
        sizeof(FRectVertex);

    UINT offset = 0;

    context->IASetVertexBuffers(
        0,
        1,
        &VertexBuffer,
        &stride,
        &offset
    );

    context->IASetIndexBuffer(
        IndexBuffer,
        DXGI_FORMAT_R32_UINT,
        0
    );

    context->IASetPrimitiveTopology(
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );
}

UINT RectBuffer::GetIndexCount() const
{
    return IndexCount;
}

void RectBuffer::Release()
{
    if (VertexBuffer != nullptr)
    {
        VertexBuffer->Release();
        VertexBuffer = nullptr;
    }

    if (IndexBuffer != nullptr)
    {
        IndexBuffer->Release();
        IndexBuffer = nullptr;
    }

    IndexCount = 0;
}