#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

#include <cstdint>

// 사각형 버텍스 하나의 정보
struct FRectVertex
{
    DirectX::XMFLOAT3 Position;
    DirectX::XMFLOAT4 Color;
};

class RectBuffer
{
public:
    RectBuffer();
    ~RectBuffer();

    // 중심 위치와 크기로 사각형 하나 생성
    bool Create(
        ID3D11Device* device,
        float x,
        float y,
        float z,
        float width,
        float height,
        const DirectX::XMFLOAT4& color
    );

    // 사각형 위치, 크기, 색상 변경
    bool Update(
        ID3D11DeviceContext* context,
        float x,
        float y,
        float z,
        float width,
        float height,
        const DirectX::XMFLOAT4& color
    );

    // 렌더링 파이프라인에 버퍼 연결
    void Bind(
        ID3D11DeviceContext* context
    ) const;

    // 버퍼 해제
    void Release();

    // DrawIndexed에 사용할 인덱스 개수
    UINT GetIndexCount() const;

private:
    // 위치와 크기로 정점 4개 계산
    void BuildVertices(
        FRectVertex vertices[4],
        float x,
        float y,
        float width,
        float height,
        const DirectX::XMFLOAT4& color
    ) const;

private:
    ID3D11Buffer* VertexBuffer;
    ID3D11Buffer* IndexBuffer;

    UINT IndexCount;
};