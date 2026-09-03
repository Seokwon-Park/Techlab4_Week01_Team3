#include "FTextBuffer.h"

FTextBuffer::FTextBuffer()
    : VertexBuffer(nullptr)
    , IndexBuffer(nullptr)
    , IndexCount(0)
{
}

FTextBuffer::~FTextBuffer()
{
    Release();
}

bool FTextBuffer::Create(
    ID3D11Device* device,
    const FFont& font,
    const std::wstring& text,
    float x,
    float y)
{
    if (device == nullptr)
    {
        return false;
    }

    // 기존 버퍼가 있다면 제거
    Release();
   
    // CPU 쪽 배열  

    std::vector<FFontVertex> vertices;

    std::vector<uint32_t> indices;

    std::vector<FFontDrawBatch> batches;
   
    // 글자마다 사각형 생성
    
    font.BuildTextMesh(
        text,
        x,
        y,
        vertices,
        indices,
		batches
    );

    if (vertices.empty() || indices.empty() || batches.empty())
    {
        return false;
    }

    DrawBatches = batches;

   IndexCount =
        static_cast<UINT>(
            indices.size()
            );
 
    // Vertex Buffer 

    D3D11_BUFFER_DESC vertexBufferDesc = {};

    vertexBufferDesc.Usage =
        D3D11_USAGE_DEFAULT;

    vertexBufferDesc.ByteWidth =
        static_cast<UINT>(
            sizeof(FFontVertex) *
            vertices.size()
            );

    vertexBufferDesc.BindFlags =
        D3D11_BIND_VERTEX_BUFFER;

    vertexBufferDesc.CPUAccessFlags = 0;


    D3D11_SUBRESOURCE_DATA vertexData = {};

    vertexData.pSysMem =
        vertices.data();

    HRESULT hr =
        device->CreateBuffer(
            &vertexBufferDesc,
            &vertexData,
            &VertexBuffer
        );

    if (FAILED(hr))
    {
        return false;
    }
   
    // Index Buffer
   
    D3D11_BUFFER_DESC indexBufferDesc = {};

    indexBufferDesc.Usage =
        D3D11_USAGE_DEFAULT;

    indexBufferDesc.ByteWidth =
        static_cast<UINT>(
            sizeof(uint32_t) *
            indices.size()
            );

    indexBufferDesc.BindFlags =
        D3D11_BIND_INDEX_BUFFER;

    indexBufferDesc.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA indexData = {};

    indexData.pSysMem =
        indices.data();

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

    return true;
}

void FTextBuffer::Bind(
    ID3D11DeviceContext* context) const
{
    if (context == nullptr)
    {
        return;
    }

    UINT stride =
        sizeof(FFontVertex);

    UINT offset = 0;

    // Vertex Buffer 연결
    context->IASetVertexBuffers(
        0,
        1,
        &VertexBuffer,
        &stride,
        &offset
    );

    // Index Buffer 연결
    context->IASetIndexBuffer(
        IndexBuffer,
        DXGI_FORMAT_R32_UINT,
        0
    );

    // 삼각형으로 렌더링
    context->IASetPrimitiveTopology(
        D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );
}

UINT FTextBuffer::GetIndexCount() const
{
    return IndexCount;
}

void FTextBuffer::ClearBuffer()
{
    if (VertexBuffer)
    {
        VertexBuffer->Release();
        VertexBuffer = nullptr;
    }

    if (IndexBuffer)
    {
        IndexBuffer->Release();
        IndexBuffer = nullptr;
    }
}

void FTextBuffer::Release()
{
	if (VertexBuffer)
	{
		VertexBuffer->Release();
		VertexBuffer = nullptr;
	}
	if (IndexBuffer)
	{
		IndexBuffer->Release();
		IndexBuffer = nullptr;
	}

	IndexCount = 0;
	DrawBatches.clear();
}

const std::vector<FFontDrawBatch>&
FTextBuffer::GetDrawBatches() const
{
    return DrawBatches;
}