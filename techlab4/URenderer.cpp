#include "URenderer.h"
#include "Sphere.h"
#include <d3dcompiler.h>

//FVertexSimple quad_vertices[] = {
//	{ 0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f , 1.0f, 0.0f},
//	{ -0.500000f, -0.5000000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f , 0.0f, 1.0f},
//	{ -0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f,0.0f, 0.0f },
//
//	{ 0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f ,  1.0f, 0.0f},
//	{ 0.500000f, -0.5000000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f,  1.0f, 1.0f },
//	{ -0.500000f, -0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f, 0.0f, 1.0f },
//};

FVertexSimple quad_vertices[] = {
	{ 0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f , 0.0f, 0.0f},
	{ -0.500000f, -0.5000000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f , 1.0f, 1.0f},
	{ -0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f,0.0f, 1.0f },

	{ 0.500000f, 0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f ,  0.0f, 0.0f},
	{ 0.500000f, -0.5000000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f,  1.0f, 0.0f },
	{ -0.500000f, -0.500000f, 0.000000f, 0.500000f, 1.000000f, 0.500000f, 1.000000f, 1.0f, 1.0f },
};

float full_quad_vertices[30] = {
	 1.000000f, 1.00000f, 0.000000f, 1.0f, 0.0f,
	 -1.000000f, -1.0000000f, 0.000000f,0.0f, 1.0f,
	 -1.000000f, 1.000000f, 0.000000f, 0.0f, 0.0f,

	 1.000000f, 1.000000f, 0.000000f, 1.0f, 0.0f,
	 1.000000f, -1.0000000f, 0.000000f, 1.0f, 1.0f ,
	 -1.000000f, -1.000000f, 0.000000f, 0.0f, 1.0f ,
};


void URenderer::Create(HWND hWindow)
{
	CreateDeviceAndSwapChain(hWindow);
	CreateFrameBuffer();
	CreateRasterizerState();
	CreateSamplerState();
	CreateDefaultTexture();
}

void URenderer::Prepare()
{
	DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
	DeviceContext->RSSetViewports(1, &ViewportInfo);
	DeviceContext->RSSetState(RasterizerState);
	
	DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);
	DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	
	
	
}

void URenderer::PrepareShader()
{
	DeviceContext->VSSetShader(SimpleVertexShader, nullptr, 0);
	DeviceContext->PSSetShader(SimplePixelShader, nullptr, 0);
	DeviceContext->IASetInputLayout(SimpleInputLayout);
	if (ConstantBuffer)
	{
		DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
		DeviceContext->PSSetConstantBuffers(0, 1, &ConstantBuffer);
	}
	if (ProjectionBuffer) DeviceContext->VSSetConstantBuffers(1, 1, &ProjectionBuffer);
}

void URenderer::PrepareBGShader()
{
	DeviceContext->VSSetShader(BGVertexShader, nullptr, 0);
	DeviceContext->PSSetShader(BGPixelShader, nullptr, 0);
	DeviceContext->IASetInputLayout(BGInputLayout);
}

void URenderer::RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices, FTexture2D* tex2D)
{
	FTexture2D* texture = tex2D != nullptr ? tex2D : DefaultTexture;
	DeviceContext->PSSetShaderResources(0, 1, &texture->ShaderResourceView);
	DeviceContext->PSSetSamplers(0, 1, &DefaultSamplerState);

	UINT offset = 0;
	DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);
	DeviceContext->Draw(numVertices, 0);
}

void URenderer::RenderBG(ID3D11Buffer* pBuffer, UINT numVertices, FTexture2D* tex2D)
{
	FTexture2D* texture = tex2D != nullptr ? tex2D : DefaultTexture;
	DeviceContext->PSSetShaderResources(0, 1, &texture->ShaderResourceView);
	DeviceContext->PSSetSamplers(0, 1, &DefaultSamplerState);

	UINT offset = 0;
	UINT stride = 20;
	DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &stride, &offset);
	DeviceContext->Draw(numVertices, 0);
}

void URenderer::CreateSphereBuffer()
{
	NumVerticesSphere = sizeof(sphere_vertices) / sizeof(FVertexSimple);
	VertexBufferSphere = CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));
}

void URenderer::CreateQuadBuffer()
{
	NumVerticesQuad = sizeof(quad_vertices) / sizeof(FVertexSimple);
	VertexBufferQuad = CreateVertexBuffer(quad_vertices, sizeof(quad_vertices));
}

void URenderer::CreateBGBuffer()
{
	NumVerticesQuad = sizeof(full_quad_vertices) / 20;
	D3D11_BUFFER_DESC vertexbufferdesc = {};
	vertexbufferdesc.ByteWidth = 120;
	vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE;
	vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA vertexbufferSRD = { full_quad_vertices };

	Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &VertexBufferBG);
}

void URenderer::CreateDeviceAndSwapChain(HWND hWindow)
{
	D3D_FEATURE_LEVEL featurelevels[] = { D3D_FEATURE_LEVEL_11_0 };
	DXGI_SWAP_CHAIN_DESC swapchaindesc = {};
	swapchaindesc.BufferDesc.Width = 0;
	swapchaindesc.BufferDesc.Height = 0;
	swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	swapchaindesc.SampleDesc.Count = 1;
	swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapchaindesc.BufferCount = 2;
	swapchaindesc.OutputWindow = hWindow;
	swapchaindesc.Windowed = TRUE;
	swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

	D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
		D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
		featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION,
		&swapchaindesc, &SwapChain, &Device, nullptr, &DeviceContext);

	SwapChain->GetDesc(&swapchaindesc);
	ViewportInfo = { 0.0f, 0.0f, (float)swapchaindesc.BufferDesc.Width, (float)swapchaindesc.BufferDesc.Height, 0.0f, 1.0f };
}

void URenderer::ReleaseDeviceAndSwapChain()
{
	if (DeviceContext) DeviceContext->Flush();
	if (SwapChain) { SwapChain->Release(); SwapChain = nullptr; }
	if (Device) { Device->Release(); Device = nullptr; }
	if (DeviceContext) { DeviceContext->Release(); DeviceContext = nullptr; }
}

void URenderer::CreateFrameBuffer()
{
	SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&FrameBuffer);
	D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
	framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
	framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
}

void URenderer::ReleaseFrameBuffer()
{
	if (FrameBuffer) { FrameBuffer->Release(); FrameBuffer = nullptr; }
	if (FrameBufferRTV) { FrameBufferRTV->Release(); FrameBufferRTV = nullptr; }
}

void URenderer::CreateRasterizerState()
{
	D3D11_RASTERIZER_DESC rasterizerdesc = {};
	rasterizerdesc.FillMode = D3D11_FILL_SOLID;
	rasterizerdesc.CullMode = D3D11_CULL_BACK;
	Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
}

void URenderer::ReleaseRasterizerState()
{
	if (RasterizerState) { RasterizerState->Release(); RasterizerState = nullptr; }
}

void URenderer::CreateSamplerState()
{
	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	HRESULT result = Device->CreateSamplerState(&samplerDesc, &DefaultSamplerState);
}

void URenderer::ReleaseSamplerState()
{
	if (DefaultSamplerState) { DefaultSamplerState->Release(); DefaultSamplerState = nullptr; }
}

void URenderer::Release()
{
	if (DefaultSamplerState) DefaultSamplerState->Release();
	if (RasterizerState) RasterizerState->Release();
	if (VertexBufferSphere) VertexBufferSphere->Release();
	if (VertexBufferQuad) VertexBufferQuad->Release();
	if (VertexBufferBG) VertexBufferBG->Release();
	DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);
	ReleaseFrameBuffer();
	ReleaseDeviceAndSwapChain();
}

void URenderer::SwapBuffer()
{
	 SwapChain->Present(1, 0);

	
}

void URenderer::CreateShader()
{
	ID3DBlob* vertexshaderCSO;
	ID3DBlob* pixelshaderCSO;

	D3DCompileFromFile(L"ShaderW0.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0, &vertexshaderCSO, nullptr);
	Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), nullptr, &SimpleVertexShader);

	D3DCompileFromFile(L"ShaderW0.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0, &pixelshaderCSO, nullptr);
	Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(), nullptr, &SimplePixelShader);

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	Device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &SimpleInputLayout);

	D3DCompileFromFile(L"ShaderBG.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0, &vertexshaderCSO, nullptr);
	Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), nullptr, &BGVertexShader);

	D3DCompileFromFile(L"ShaderBG.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0, &pixelshaderCSO, nullptr);
	Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(), nullptr, &BGPixelShader);
	
	D3D11_INPUT_ELEMENT_DESC layout2[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	Device->CreateInputLayout(layout2, ARRAYSIZE(layout2), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &BGInputLayout);
	Stride = sizeof(FVertexSimple);

	vertexshaderCSO->Release();
	pixelshaderCSO->Release();
}

void URenderer::ReleaseShader()
{
	if (SimpleInputLayout) { SimpleInputLayout->Release(); SimpleInputLayout = nullptr; }
	if (BGInputLayout) { BGInputLayout->Release(); BGInputLayout = nullptr; }
	if (SimplePixelShader) { SimplePixelShader->Release(); SimplePixelShader = nullptr; }
	if (BGPixelShader) { BGPixelShader->Release(); BGPixelShader = nullptr; }
	if (SimpleVertexShader) { SimpleVertexShader->Release(); SimpleVertexShader = nullptr; }
	if (BGVertexShader) { BGVertexShader->Release(); BGVertexShader = nullptr; }
}

ID3D11Buffer* URenderer::CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth)
{
	D3D11_BUFFER_DESC vertexbufferdesc = {};
	vertexbufferdesc.ByteWidth = byteWidth;
	vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE;
	vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	D3D11_SUBRESOURCE_DATA vertexbufferSRD = { vertices };
	ID3D11Buffer* vertexBuffer;
	Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &vertexBuffer);
	return vertexBuffer;
}

void URenderer::ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer)
{
	if (vertexBuffer) vertexBuffer->Release();
}

void URenderer::CreateConstantBuffer()
{
	D3D11_BUFFER_DESC constantbufferdesc = {};
	constantbufferdesc.ByteWidth = sizeof(FConstants);
	constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC;
	constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	Device->CreateBuffer(&constantbufferdesc, nullptr, &ConstantBuffer);
}

void URenderer::CreateProjectionBuffer()
{
	D3D11_BUFFER_DESC constantbufferdesc = {};
	constantbufferdesc.ByteWidth = sizeof(DirectX::XMMATRIX);
	constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC;
	constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	Device->CreateBuffer(&constantbufferdesc, nullptr, &ProjectionBuffer);


}

void URenderer::ReleaseConstantBuffer()
{
	if (ConstantBuffer) { ConstantBuffer->Release(); ConstantBuffer = nullptr; }
	if (ProjectionBuffer) { ProjectionBuffer->Release(); ProjectionBuffer = nullptr; }
}

void URenderer::UpdateConstant(FVector Position, FVector Rotation, FVector Scale, FVector Color)
{
	if (ConstantBuffer)
	{
		FConstants constant;

		DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(Position.x, Position.y, Position.z);
		DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(DirectX::XMConvertToRadians(Rotation.x),
			DirectX::XMConvertToRadians(Rotation.y),
			DirectX::XMConvertToRadians(Rotation.z));
		DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z);

		DirectX::XMMATRIX worldMatrix = scale * rotation * translation;
		constant.World= DirectX::XMMatrixTranspose(worldMatrix);
		constant.Color = Color;

		D3D11_MAPPED_SUBRESOURCE mappedResource{};
		HRESULT hr = DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
		memcpy(mappedResource.pData, &constant, sizeof(FConstants));

		DeviceContext->Unmap(ConstantBuffer, 0);
	}
}

void URenderer::UpdateProjection(float OrthographicsSize, float AspectRatio)
{
	float Half = OrthographicsSize / 2.0f;
	DirectX::XMMATRIX orthoMatrix = DirectX::XMMatrixOrthographicOffCenterLH(-Half * AspectRatio, Half * AspectRatio, -Half, Half, 0.0f, 1.0f);

	DirectX::XMMATRIX transposedMatrix = DirectX::XMMatrixTranspose(orthoMatrix);
	ProjectionMatrix = transposedMatrix;

	D3D11_MAPPED_SUBRESOURCE mappedResource{};
	HRESULT hr = DeviceContext->Map(ProjectionBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	memcpy(mappedResource.pData, &ProjectionMatrix, sizeof(DirectX::XMMATRIX));
	DeviceContext->Unmap(ProjectionBuffer, 0);
}

void URenderer::CreateDefaultTexture()
{
	FTexture2DData data;
	data.Width = 1;
	data.Height = 1;
	data.Pixels.resize(4);
	for (int i = 0;i < 3; i++)
	{
		data.Pixels[i] = 255;
	}
	DefaultTexture = CreateTexture2D(data);
}

void URenderer::ReleaseDefaultTexture()
{
	delete DefaultTexture;
}

FTexture2D* URenderer::CreateTexture2D(const FTexture2DData& Data)
{
	FTexture2D* texture = new FTexture2D();

	D3D11_TEXTURE2D_DESC textureDesc = {};
	textureDesc.Width = Data.Width;
	textureDesc.Height = Data.Height;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = 1;
	textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	textureDesc.CPUAccessFlags = 0;

	if (Data.Pixels.empty())
	{
		delete texture;
		return nullptr;
	}

	D3D11_SUBRESOURCE_DATA subResourceData = {};
	subResourceData.pSysMem = Data.Pixels.data();
	subResourceData.SysMemPitch = Data.Width * 4;

	HRESULT result = Device->CreateTexture2D(&textureDesc, &subResourceData, &texture->Texture);
	if (SUCCEEDED(result))
	{
		Device->CreateShaderResourceView(texture->Texture, nullptr, &texture->ShaderResourceView);
	}
	else
	{
		delete texture;
		return nullptr;
	}

	return texture;
}
