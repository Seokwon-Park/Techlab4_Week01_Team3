#pragma once

#include <d3d11.h>
#include <string>
#include <vector>
#include <cstdint>

#include "FFont.h"


class FTextBuffer
{
public:

    FTextBuffer();

    ~FTextBuffer();


    // 문자열을 가지고 Vertex / Index Buffer 생성
    bool Create(
        ID3D11Device* device,
        const FFont& font,
        const std::string& text,
        float x,
        float y
    );


    // 버퍼 해제
    void Release();


    // 렌더링 직전에 버퍼 연결
    void Bind(
        ID3D11DeviceContext* context
    ) const;


    // Index 개수
    UINT GetIndexCount() const;

    //TextBuffer Clear
    void ClearBuffer();


private:

    ID3D11Buffer* VertexBuffer;

    ID3D11Buffer* IndexBuffer;

    UINT IndexCount;
};