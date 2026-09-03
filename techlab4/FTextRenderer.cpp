#include "FTextRenderer.h"
//#include <cstring>
#include <vector>
#include <cstdio>
#include <cstdint>
#include <memory> 

using Microsoft::WRL::ComPtr;

#pragma pack(push, 1)

struct FTGAHeader
{
    uint8_t IdLength;
    uint8_t ColorMapType;
    uint8_t ImageType;

    uint16_t ColorMapFirst;
    uint16_t ColorMapLength;
    uint8_t ColorMapDepth;

    uint16_t XOrigin;
    uint16_t YOrigin;

    uint16_t Width;
    uint16_t Height;

    uint8_t PixelDepth;
    uint8_t ImageDescriptor;
};

#pragma pack(pop)

FTextRenderer::FTextRenderer()
    : ProjectionBuffer(nullptr)
    , TextVertexShader(nullptr)
    , TextPixelShader(nullptr)
    , TextInputLayout(nullptr)
    , SamplerState(nullptr)
    , BlendState(nullptr)
    , Device(nullptr)
    , DeviceContext(nullptr)
    , DrawConstantBuffer(nullptr)
    , DrawConstantData(DirectX::XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f), DirectX::XMFLOAT2(0.f, 0.f), 1.f, 0.f)
{
}


FTextRenderer::~FTextRenderer()
{
    Release();
}

bool FTextRenderer::Initialize(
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

    Device = device;
    DeviceContext = context;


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

      //DrawParams Constant Buffer
      D3D11_BUFFER_DESC DrawParamsDesc = {};
      DrawParamsDesc.Usage = D3D11_USAGE_DYNAMIC;
      DrawParamsDesc.ByteWidth = sizeof(TextDrawParams);
      DrawParamsDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
      DrawParamsDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
      hr = device->CreateBuffer(&DrawParamsDesc, nullptr, &DrawConstantBuffer);
      if (FAILED(hr))
      {
          DebugBreak();
          return false;
      }


      if (!CreateShaders(device))
      {
          return false;
      }

      // Sampler

      if (!CreateSampler(device))
      {
          return false;
      }

      // Alpha Blend

      if (!CreateBlendState(device))
      {
          return false;
      }

      // 직교 투영

     UpdateProjection(
          context,
          screenWidth,
          screenHeight
      );
    

    DirectX::XMMATRIX ortho =
        DirectX::XMMatrixOrthographicOffCenterLH(
            0.0f,
            screenWidth,
            screenHeight,
            0.0f,
            0.0f,
            1.0f
        );

    ProjectionMatrix =
        DirectX::XMMatrixTranspose(ortho);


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

    if (FontTextures.empty())
    {
        return;
    }

    // Input 레이아웃 연결
    context->IASetInputLayout(
        TextInputLayout
    );


    // Vertex / Index Buffer 연결
    textBuffer.Bind(
        context
    );


    // Vertex Shader
    context->VSSetShader(
        TextVertexShader,
        nullptr,
        0
    );

    // 텍스트용 Projection 연결
    BindProjection(context);

    //Draw Param Constant Buffer 연결
    D3D11_MAPPED_SUBRESOURCE mapped;
    context->Map(DrawConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    memcpy(mapped.pData, &DrawConstantData, sizeof(DrawConstantData));
    context->Unmap(DrawConstantBuffer, 0);

    context->VSSetConstantBuffers(1, 1, &DrawConstantBuffer);


    //  픽셀 Shader
    context->PSSetShader(
        TextPixelShader,
        nullptr,
        0
    );



    context->PSSetSamplers(
        0,
        1,
        &SamplerState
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

    for (const FFontDrawBatch& batch :
        textBuffer.GetDrawBatches())
    {
        auto textureIt =
            FontTextures.find(batch.Page);

        if (textureIt == FontTextures.end() ||
            textureIt->second == nullptr)
        {
            continue;
        }

        ID3D11ShaderResourceView* texture =
            textureIt->second;

        context->PSSetShaderResources(
            0,
            1,
            &texture
        );

        context->DrawIndexed(
            batch.IndexCount,
            batch.StartIndex,
            0
        );
    }

    ///////////////////////////////////////////////////////////
    // 텍스트 렌더링에 사용한 리소스 해제
    ID3D11ShaderResourceView* nullSRV = nullptr;
    context->PSSetShaderResources(0, 1, &nullSRV);

    // 텍스트용 알파 블렌딩 해제
    context->OMSetBlendState(
        nullptr,
        nullptr,
        0xffffffff
    );
    /////////////////////////////////////////////////////////

}

void FTextRenderer::Release()
{
    if (ProjectionBuffer)
    {
        ProjectionBuffer->Release();
        ProjectionBuffer = nullptr;
    }

    if (SamplerState)
    {
        SamplerState->Release();
        SamplerState = nullptr;
    }


    for (auto& pair : FontTextures)
    {
        if (pair.second)
        {
            pair.second->Release();
            pair.second = nullptr;
        }
    }

    FontTextures.clear();


    if (TextInputLayout)
    {
        TextInputLayout->Release();
        TextInputLayout = nullptr;
    }


    if (TextPixelShader)
    {
        TextPixelShader->Release();
        TextPixelShader = nullptr;
    }


    if (TextVertexShader)
    {
        TextVertexShader->Release();
        TextVertexShader = nullptr;
    }


    if (ProjectionBuffer)
    {
        ProjectionBuffer->Release();
        ProjectionBuffer = nullptr;
    }
}
bool FTextRenderer::CreateShaders(
    ID3D11Device* device)
{
    if (device == nullptr)
    {
        return false;
    }
    ID3DBlob* vertexBlob = nullptr;
    ID3DBlob* pixelBlob = nullptr;
    ID3DBlob* errorBlob = nullptr;

    //버텍스 셰이더 컴파일

    HRESULT hr =
        D3DCompileFromFile(
            L"TextVertexShader.hlsl", 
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
        if (errorBlob)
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
    // 픽셀 셰이더 컴파일
    hr =
        D3DCompileFromFile(
            L"TextPixelShader.hlsl",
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
        if (errorBlob)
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

    // 버텍스 셰이더 생성

    hr =
        device->CreateVertexShader(
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            nullptr,
            &TextVertexShader
        );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();

        return false;
    }

    //픽셀 셰이더 생성

    hr =
        device->CreatePixelShader(
            pixelBlob->GetBufferPointer(),
            pixelBlob->GetBufferSize(),
            nullptr,
            &TextPixelShader
        );

    if (FAILED(hr))
    {
        vertexBlob->Release();
        pixelBlob->Release();

        return false;
    }

    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            0,
            D3D11_INPUT_PER_VERTEX_DATA,
            0
        },

        {
            "TEXCOORD",
            0,
            DXGI_FORMAT_R32G32_FLOAT,
            0,
            D3D11_APPEND_ALIGNED_ELEMENT,
            D3D11_INPUT_PER_VERTEX_DATA,
            0
        }
    };

    hr =
        device->CreateInputLayout(
            layout,
            2,
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            &TextInputLayout
        );

    vertexBlob->Release();
    pixelBlob->Release();

    if (FAILED(hr))
    {
        return false;
    }

    return true;
}



bool FTextRenderer::CreateSampler(
    ID3D11Device* device)
{
    if (device == nullptr)
    {
        return false;
    }


    D3D11_SAMPLER_DESC samplerDesc{};


    samplerDesc.Filter =
        D3D11_FILTER_MIN_MAG_MIP_LINEAR;


    samplerDesc.AddressU =
        D3D11_TEXTURE_ADDRESS_CLAMP;

    samplerDesc.AddressV =
        D3D11_TEXTURE_ADDRESS_CLAMP;

    samplerDesc.AddressW =
        D3D11_TEXTURE_ADDRESS_CLAMP;


    samplerDesc.ComparisonFunc =
        D3D11_COMPARISON_ALWAYS;


    samplerDesc.MinLOD = 0.0f;

    samplerDesc.MaxLOD =
        D3D11_FLOAT32_MAX;


    HRESULT hr =
        device->CreateSamplerState(
            &samplerDesc,
            &SamplerState
        );


    return SUCCEEDED(hr);
}

bool FTextRenderer::CreateBlendState(
    ID3D11Device* device)
{
    if (device == nullptr)
    {
        return false;
    }


    D3D11_BLEND_DESC blendDesc{};


    blendDesc.RenderTarget[0].BlendEnable =
        TRUE;


    // 글자 이미지의 Alpha 사용  투명화 작업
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

void FTextRenderer::UpdateScaleDrawConstantData(float newscale)
{
    DrawConstantData.scale = newscale;
}

void FTextRenderer::UpdateOffsetDrawConstantData(DirectX::XMFLOAT2 newoffset)
{
    DrawConstantData.offset = newoffset;
}

bool FTextRenderer::LoadFontTexture(
    ID3D11Device* device,
    int page,
    const wchar_t* filePath)
{
    if (device == nullptr || filePath == nullptr)
    {
        return false;
    }





    // ========================================================
    // 1. TGA 파일 열기
    // ========================================================

    FILE* rawFile = nullptr;

    if (_wfopen_s(
        &rawFile,
        filePath,
        L"rb") != 0)
    {
        return false;
    }


    if (rawFile == nullptr)
    {
        return false;
    }


    // 함수 중간에 return 되어도 자동 fclose
    std::unique_ptr < FILE, decltype(&std::fclose) >
        file(rawFile, &std::fclose);


    // ========================================================
    // 2. TGA Header 읽기
    // ========================================================

    FTGAHeader header{};


    if (std::fread(
        &header,
        sizeof(FTGAHeader),
        1,
        file.get()) != 1)
    {
        return false;
    }


    // ========================================================
    // 3. 기본적인 파일 검사
    // ========================================================

    if (header.Width == 0 ||
        header.Height == 0)
    {
        return false;
    }


    // 현재 로더에서는 Color Map 방식은 사용하지 않음
    if (header.ColorMapType != 0)
    {
        return false;
    }


    // --------------------------------------------------------
    // ImageType
    //
    // 2  = 일반 True Color
    // 3  = 일반 Grayscale
    // 10 = RLE True Color
    // 11 = RLE Grayscale
    // --------------------------------------------------------

    bool isTrueColor =
        header.ImageType == 2 ||
        header.ImageType == 10;


    bool isGrayscale =
        header.ImageType == 3 ||
        header.ImageType == 11;


    bool isRLE =
        header.ImageType == 10 ||
        header.ImageType == 11;


    if (!isTrueColor && !isGrayscale)
    {
        return false;
    }


    // ========================================================
    // 4. 픽셀 크기 확인
    // ========================================================

    int sourceBytesPerPixel = 0;


    if (isTrueColor)
    {
        // 24bit = BGR
        if (header.PixelDepth == 24)
        {
            sourceBytesPerPixel = 3;
        }

        // 32bit = BGRA
        else if (header.PixelDepth == 32)
        {
            sourceBytesPerPixel = 4;
        }

        else
        {
            return false;
        }
    }
    else
    {
        // Grayscale
        if (header.PixelDepth == 8)
        {
            sourceBytesPerPixel = 1;
        }
        else
        {
            return false;
        }
    }


    // ========================================================
    // 5. Image ID 영역 건너뛰기
    // ========================================================

    if (header.IdLength > 0)
    {
        if (fseek(
            file.get(),
            header.IdLength,
            SEEK_CUR) != 0)
        {
            return false;
        }
    }


    const UINT width =
        static_cast<UINT>(header.Width);

    const UINT height =
        static_cast<UINT>(header.Height);


    const size_t pixelCount =
        static_cast<size_t>(width) *
        static_cast<size_t>(height);


    // DirectX에는 RGBA 4byte 형태로 전달
    std::vector<uint8_t> pixels(
        pixelCount * 4
    );


    // ========================================================
    // 6. TGA 이미지 방향 확인
    // ========================================================

    // bit 5
    // 1 = 위쪽부터 저장
    // 0 = 아래쪽부터 저장

    bool topOrigin =
        (header.ImageDescriptor & 0x20) != 0;


    // bit 4
    // 1 = 오른쪽부터 저장
    // 0 = 왼쪽부터 저장

    bool rightOrigin =
        (header.ImageDescriptor & 0x10) != 0;


    // ========================================================
    // TGA 픽셀 하나 읽기
    // ========================================================

    auto ReadPixel =
        [&](uint8_t rgba[4]) -> bool
        {
            uint8_t source[4] =
            {
                0,
                0,
                0,
                255
            };


            if (fread(
                source,
                sourceBytesPerPixel,
                1,
                file.get()) != 1)
            {
                return false;
            }


            // ----------------------------------------
            // Grayscale
            // ----------------------------------------

            if (isGrayscale)
            {
                rgba[0] = source[0];
                rgba[1] = source[0];
                rgba[2] = source[0];
                rgba[3] = 255;

                return true;
            }


            // ----------------------------------------
            // TGA = BGR(A)
            // DirectX = RGBA
            //
            // 따라서 R/B를 뒤집어 줌
            // ----------------------------------------

            rgba[0] = source[2]; // R
            rgba[1] = source[1]; // G
            rgba[2] = source[0]; // B


            if (sourceBytesPerPixel == 4)
            {
                rgba[3] = source[3];
            }
            else
            {
                rgba[3] = 255;
            }


            return true;
        };


    // ========================================================
    // RGBA 픽셀을 올바른 위치에 저장
    // ========================================================

    auto WritePixel =
        [&](size_t sourceIndex,
            const uint8_t rgba[4])
        {
            size_t sourceX =
                sourceIndex % width;

            size_t sourceY =
                sourceIndex / width;


            size_t destX =
                rightOrigin
                ? (width - 1 - sourceX)
                : sourceX;


            size_t destY =
                topOrigin
                ? sourceY
                : (height - 1 - sourceY);


            size_t destIndex =
                (destY * width + destX) * 4;


            pixels[destIndex + 0] = rgba[0];
            pixels[destIndex + 1] = rgba[1];
            pixels[destIndex + 2] = rgba[2];
            pixels[destIndex + 3] = rgba[3];
        };


    // ========================================================
    // 7. 비압축 TGA
    // ========================================================

    if (!isRLE)
    {
        for (size_t i = 0;
            i < pixelCount;
            ++i)
        {
            uint8_t rgba[4];


            if (!ReadPixel(rgba))
            {
                return false;
            }


            WritePixel(
                i,
                rgba
            );
        }
    }


    // ========================================================
    // 8. RLE 압축 TGA
    // ========================================================

    else
    {
        size_t pixelIndex = 0;


        while (pixelIndex < pixelCount)
        {
            uint8_t packetHeader = 0;


            if (fread(
                &packetHeader,
                1,
                1,
                file.get()) != 1)
            {
                return false;
            }


            int count =
                (packetHeader & 0x7F) + 1;


            // ====================================
            // RLE Packet
            //
            // 픽셀 하나를 여러 번 반복
            // ====================================

            if (packetHeader & 0x80)
            {
                uint8_t rgba[4];


                if (!ReadPixel(rgba))
                {
                    return false;
                }


                for (int i = 0;
                    i < count;
                    ++i)
                {
                    if (pixelIndex >= pixelCount)
                    {
                        break;
                    }


                    WritePixel(
                        pixelIndex,
                        rgba
                    );


                    ++pixelIndex;
                }
            }


            // ====================================
            // Raw Packet
            //
            // 픽셀을 하나씩 읽음
            // ====================================

            else
            {
                for (int i = 0;
                    i < count;
                    ++i)
                {
                    if (pixelIndex >= pixelCount)
                    {
                        break;
                    }


                    uint8_t rgba[4];


                    if (!ReadPixel(rgba))
                    {
                        return false;
                    }


                    WritePixel(
                        pixelIndex,
                        rgba
                    );


                    ++pixelIndex;
                }
            }
        }
    }


    // ========================================================
    // 9. Direct3D Texture2D 생성
    // ========================================================

    D3D11_TEXTURE2D_DESC textureDesc{};


    textureDesc.Width =
        width;

    textureDesc.Height =
        height;


    textureDesc.MipLevels =
        1;

    textureDesc.ArraySize =
        1;


    textureDesc.Format =
        DXGI_FORMAT_R8G8B8A8_UNORM;


    textureDesc.SampleDesc.Count =
        1;

    textureDesc.SampleDesc.Quality =
        0;


    textureDesc.Usage =
        D3D11_USAGE_DEFAULT;


    textureDesc.BindFlags =
        D3D11_BIND_SHADER_RESOURCE;


    textureDesc.CPUAccessFlags =
        0;

    textureDesc.MiscFlags =
        0;


    // ========================================================
    // 초기 픽셀 데이터
    // ========================================================

    D3D11_SUBRESOURCE_DATA textureData{};


    textureData.pSysMem =
        pixels.data();


    textureData.SysMemPitch =
        width * 4;


    textureData.SysMemSlicePitch =
        0;


    // ========================================================
    // Texture 생성
    // ========================================================

    ID3D11Texture2D* texture =
        nullptr;


    HRESULT hr =
        device->CreateTexture2D(
            &textureDesc,
            &textureData,
            &texture
        );


    if (FAILED(hr))
    {
        return false;
    }


    // ========================================================
    // 10. Shader Resource View 생성
    // ========================================================

    ID3D11ShaderResourceView* newTexture = nullptr;

    hr =
        device->CreateShaderResourceView(
            texture,
            nullptr,
            &newTexture
        );

    texture->Release();

    if (FAILED(hr))
    {
        return false;
    }

    // 같은 페이지를 다시 로드할 경우 기존 텍스처 해제
    auto existing =
        FontTextures.find(page);

    if (existing != FontTextures.end())
    {
        if (existing->second)
        {
            existing->second->Release();
        }

        FontTextures.erase(existing);
    }

    FontTextures[page] = newTexture;

    return true;
}