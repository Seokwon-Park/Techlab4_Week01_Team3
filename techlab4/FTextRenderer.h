#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include <d3dcompiler.h>
#include "FTextBuffer.h"
#include <cstring>
#include <wincodec.h>
#include <wrl/client.h>
#include <unordered_map>

#pragma comment(lib, "windowscodecs.lib")

using Microsoft::WRL::ComPtr;

struct TextDrawParams
{
    DirectX::XMFLOAT4 textColor;
    DirectX::XMFLOAT2 offset;
    float scale;
    float pad;
};

class FTextRenderer
{
public:

    FTextRenderer();
    ~FTextRenderer();


    bool Initialize(
        ID3D11Device* device,
        ID3D11DeviceContext* context,
        float screenWidth,
        float screenHeight
    );

    bool LoadFontTexture(
        ID3D11Device* device,
        int page,
        const wchar_t* filePath
    );

   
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

    void Release();

    ID3D11Device* GetDevice()const { return Device; }
    ID3D11DeviceContext* GetDeviceContext()const { return DeviceContext; }

    //DrawConstant 멤버 업데이트
    void UpdateScaleDrawConstantData(float newscale);
    void UpdateOffsetDrawConstantData(DirectX::XMFLOAT2 newoffset);

private:

    bool CreateShaders(
        ID3D11Device* device
    );


    bool CreateSampler(
        ID3D11Device* device
    );

    bool CreateBlendState(
        ID3D11Device* device
    );


private:

    ID3D11Buffer* ProjectionBuffer;

    DirectX::XMMATRIX ProjectionMatrix;

    //폰트 셰이더
    ID3D11VertexShader* TextVertexShader;
    ID3D11PixelShader* TextPixelShader;
    ID3D11InputLayout* TextInputLayout;


	//페이지별 폰트 텍스처 저장
    std::unordered_map<
        int,
        ID3D11ShaderResourceView*
    > FontTextures;

    // 텍스처 샘플 읽기
    ID3D11SamplerState* SamplerState;


    // 글자 배경 투명 처리
    ID3D11BlendState* BlendState;

    ID3D11Device* Device;
    ID3D11DeviceContext* DeviceContext;

    ID3D11Buffer* DrawConstantBuffer;
    TextDrawParams DrawConstantData;

};