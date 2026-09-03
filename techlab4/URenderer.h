#pragma once
#pragma once

#include <windows.h>
#include <d3d11.h>
#include "FVector.h"
#include "FVertexSimple.h"
#include "Texture2D.h"
#include <DirectXMath.h>


class URenderer
{
public:
	struct FConstants
	{
		DirectX::XMMATRIX World;
		FVector Color;
		float pad;
	};

	ID3D11Device* Device = nullptr;
	ID3D11DeviceContext* DeviceContext = nullptr;
	IDXGISwapChain* SwapChain = nullptr;
	ID3D11Texture2D* FrameBuffer = nullptr;
	ID3D11RenderTargetView* FrameBufferRTV = nullptr;
	ID3D11RasterizerState* RasterizerState = nullptr;
	ID3D11Buffer* ConstantBuffer = nullptr;
	ID3D11Buffer* ProjectionBuffer = nullptr;
	FLOAT ClearColor[4] = { 0.025f, 0.025f, 0.025f, 1.0f };
	D3D11_VIEWPORT ViewportInfo;
	ID3D11VertexShader* SimpleVertexShader = nullptr;
	ID3D11PixelShader* SimplePixelShader = nullptr;

	ID3D11VertexShader* BGVertexShader = nullptr;
	ID3D11PixelShader* BGPixelShader = nullptr;

	ID3D11InputLayout* SimpleInputLayout = nullptr;

	ID3D11InputLayout* BGInputLayout = nullptr;
	unsigned int Stride = 0;
	ID3D11Buffer* VertexBufferSphere = nullptr;
	ID3D11Buffer* VertexBufferQuad = nullptr;
	ID3D11Buffer* VertexBufferBG = nullptr;
	UINT NumVerticesSphere = 0;
	UINT NumVerticesQuad = 0;

	ID3D11SamplerState* DefaultSamplerState = nullptr;

	DirectX::XMMATRIX WorldMatrix;
	DirectX::XMMATRIX ProjectionMatrix;

	FTexture2D* DefaultTexture;

	void Create(HWND hWindow);
	void Prepare();
	void PrepareShader();
	void PrepareBGShader();
	void RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices, FTexture2D* tex2D);
	void RenderBG(ID3D11Buffer* pBuffer, UINT numVertices, FTexture2D* tex2D);
	void CreateSphereBuffer();
	void CreateQuadBuffer();
	void CreateBGBuffer();
	void CreateDeviceAndSwapChain(HWND hWindow);
	void ReleaseDeviceAndSwapChain();
	void CreateFrameBuffer();
	void ReleaseFrameBuffer();
	void CreateRasterizerState();
	void ReleaseRasterizerState();
	void CreateSamplerState();
	void ReleaseSamplerState();
	void Release();
	void SwapBuffer();
	void CreateShader();
	void ReleaseShader();
	ID3D11Buffer* CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth);
	void ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer);
	void CreateConstantBuffer();
	void CreateProjectionBuffer();
	void ReleaseConstantBuffer();
	void UpdateConstant(FVector Position, FVector Rotation, FVector Scale, FVector Color = FVector(1.0f, 1.0f, 1.0f));
	void UpdateProjection(float InWidth, float InHeight);
	void CreateDefaultTexture();
	void ReleaseDefaultTexture();


	FTexture2D* CreateTexture2D(const FTexture2DData& Data);

    //텍스트 렌더러에서 공유할 것들
    ID3D11Device* GetDevice() const { return Device; }
    ID3D11DeviceContext* GetDeviceContext() const { return DeviceContext; }
    IDXGISwapChain* GetSwapChain() const { return SwapChain; }
    ID3D11Texture2D* GetFrameBuffer() const { return FrameBuffer; }
    ID3D11RenderTargetView* GetFrameBufferRTV() const { return FrameBufferRTV; }
    D3D11_VIEWPORT GetViewportInfo() const { return ViewportInfo; }

};