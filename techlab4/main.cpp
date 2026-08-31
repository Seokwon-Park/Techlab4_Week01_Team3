#include <windows.h>

#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include <d3d11.h>
#include <d3dcompiler.h>

#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"

#include "FVertexSimple.h"
#include "FVector.h"
#include "Sphere.h"

#include "Input.h"

// FVector 연산자 오버로딩
FVector operator+(const FVector& a, const FVector& b) { return FVector(a.x + b.x, a.y + b.y, a.z + b.z); }
FVector operator-(const FVector& a, const FVector& b) { return FVector(a.x - b.x, a.y - b.y, a.z - b.z); }
FVector operator*(const FVector& v, float s) { return FVector(v.x * s, v.y * s, v.z * s); }
FVector operator/(const FVector& v, float s) { return FVector(v.x / s, v.y / s, v.z / s); }
float Dot(const FVector& a, const FVector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
float LengthSqr(const FVector& v) { return Dot(v, v); }
float Length(const FVector& v) { return sqrtf(LengthSqr(v)); }
FVector Normalize(const FVector& v) { float len = Length(v); return (len > 0) ? v / len : FVector(0, 0, 0); }

class URenderer;

class UPrimitive
{
public:
    virtual ~UPrimitive() {}
    virtual void UpdatePrimitive(float t) = 0;
    virtual void RenderPrimitive(URenderer& renderer) = 0;
    virtual bool HandleCollision(UPrimitive* other) = 0;
    virtual void ApplyVelocity(const FVector& v) = 0;
};

// UBall class
class UBall : public UPrimitive
{
public:
    FVector Location;
    FVector Velocity;
    float Radius;
    float Mass;
    static int TotalNumBalls;

    const float leftBorder = -1.0f;
    const float rightBorder = 1.0f;
    const float topBorder = 1.0f;
    const float bottomBorder = -1.0f;

    FVector Rotation;
    FVector AngularVelocity;

    static bool bEnableRotation;
    static bool bEnableSplit;

    int HitCount;

    UBall()
    {
        Radius = 0.07f + (static_cast<float>(rand()) / RAND_MAX) * 0.1f;
        Mass = Radius;

        float range = 0.8f;
        Location.x = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * range;
        Location.y = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * range;
        Location.z = 0.0f;

        float speed = 0.015f;
        Velocity.x = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * speed;
        Velocity.y = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * speed;
        Velocity.z = 0.0f;

        Rotation = FVector(0, 0, 0);

        float rotSpeed = 0.1f;
        AngularVelocity.x = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
        AngularVelocity.y = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
        AngularVelocity.z = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;

        HitCount = 0;
        TotalNumBalls++;
    }

    virtual ~UBall()
    {
        TotalNumBalls--;
    }

    // UBall Update  벽 충돌 및 회전 적용
    void UpdatePrimitive(float t) override
    {
        Location = Location + Velocity;

        if (bEnableRotation)
        {
            Rotation = Rotation + AngularVelocity;
        }

        float restitution = 1.0f;

        if (Location.x < leftBorder + Radius)
        {
            Location.x = leftBorder +Radius;
            Velocity.x *= -restitution;
        }
        else if (Location.x > rightBorder - Radius)
        {
            Location.x = rightBorder -Radius;
            Velocity.x *= -restitution;
        }

        if (Location.y > topBorder - Radius)
        {
            Location.y = topBorder -Radius;
            Velocity.y *= -restitution;
        }
        else if (Location.y < bottomBorder + Radius)
        {
            Location.y = bottomBorder +Radius;
            Velocity.y *= -restitution;
        }
    }

    void RenderPrimitive(URenderer& renderer) override;

    // 충돌 처리
    bool HandleCollision(UPrimitive* other) override
    {
        UBall* otherBall = dynamic_cast<UBall*>(other);
        if (!otherBall) return false;

        FVector delta = Location - otherBall->Location;
        float distSqr = LengthSqr(delta);
        float sumRadius = Radius + otherBall->Radius;

        if (distSqr <= sumRadius * sumRadius)
        {
            float dist = sqrtf(distSqr);
            if (dist < 0.0001f) return false;

            FVector normal = delta / dist;
            float overlap = sumRadius - dist;
            FVector correction = normal * (overlap * 0.5f);
            Location = Location + correction;
            otherBall->Location = otherBall->Location - correction;

            FVector relVel = Velocity - otherBall->Velocity;
            float velAlongNormal = Dot(relVel, normal);

            //if (velAlongNormal > 0) return false;
            float e = 1.0f;
            float j = -(1.0f + e) * velAlongNormal;
            j /= (1.0f / Mass + 1.0f / otherBall->Mass);

            FVector impulse = normal * j;

            Velocity = Velocity + (impulse / Mass);
            otherBall->Velocity = otherBall->Velocity - (impulse / otherBall->Mass);

            if (bEnableSplit)
            {
                this->HitCount++;
                otherBall->HitCount++;
            }
            return true;
        }
        return false;
    }

    // 속도 적용
    void ApplyVelocity(const FVector& v) override
    {
        Velocity = Velocity + v;
    }
};

int UBall::TotalNumBalls = 0;
bool UBall::bEnableRotation = true;
bool UBall::bEnableSplit = false;

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
	case WM_KEYDOWN:
        FInput::SetKeyDown(wParam, true);
		if (wParam == VK_ESCAPE)
		{
			PostQuitMessage(0);
		}
		break;

    case WM_KEYUP:
        FInput::SetKeyDown(wParam, false);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

class URenderer
{
public:
    ID3D11Device* Device = nullptr;
    ID3D11DeviceContext* DeviceContext = nullptr;
    IDXGISwapChain* SwapChain = nullptr;
    ID3D11Texture2D* FrameBuffer = nullptr;
    ID3D11RenderTargetView* FrameBufferRTV = nullptr;
    ID3D11RasterizerState* RasterizerState = nullptr;
    ID3D11Buffer* ConstantBuffer = nullptr;
    FLOAT ClearColor[4] = { 0.025f, 0.025f, 0.025f, 1.0f };
    D3D11_VIEWPORT ViewportInfo;
    ID3D11VertexShader* SimpleVertexShader;
    ID3D11PixelShader* SimplePixelShader;
    ID3D11InputLayout* SimpleInputLayout;
    unsigned int Stride;
    ID3D11Buffer* VertexBufferSphere = nullptr;
    UINT NumVerticesSphere = 0;

    void Create(HWND hWindow)
    {
        CreateDeviceAndSwapChain(hWindow);
        CreateFrameBuffer();
        CreateRasterizerState();
    }

    void Prepare()
    {
        DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);
        DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        DeviceContext->RSSetViewports(1, &ViewportInfo);
        DeviceContext->RSSetState(RasterizerState);
        DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
        DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
    }

    void PrepareShader()
    {
        DeviceContext->VSSetShader(SimpleVertexShader, nullptr, 0);
        DeviceContext->PSSetShader(SimplePixelShader, nullptr, 0);
        DeviceContext->IASetInputLayout(SimpleInputLayout);
        if (ConstantBuffer) DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
    }

    void RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices)
    {
        UINT offset = 0;
        DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);
        DeviceContext->Draw(numVertices, 0);
    }

    void CreateSphereBuffer()
    {
        NumVerticesSphere = sizeof(sphere_vertices) / sizeof(FVertexSimple);
        VertexBufferSphere = CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));
    }

    void CreateDeviceAndSwapChain(HWND hWindow)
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

    void ReleaseDeviceAndSwapChain()
    {
        if (DeviceContext) DeviceContext->Flush();
        if (SwapChain) { SwapChain->Release(); SwapChain = nullptr; }
        if (Device) { Device->Release(); Device = nullptr; }
        if (DeviceContext) { DeviceContext->Release(); DeviceContext = nullptr; }
    }

    void CreateFrameBuffer()
    {
        SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&FrameBuffer);
        D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
        framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
        framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
    }

    void ReleaseFrameBuffer()
    {
        if (FrameBuffer) { FrameBuffer->Release(); FrameBuffer = nullptr; }
        if (FrameBufferRTV) { FrameBufferRTV->Release(); FrameBufferRTV = nullptr; }
    }

    void CreateRasterizerState()
    {
        D3D11_RASTERIZER_DESC rasterizerdesc = {};
        rasterizerdesc.FillMode = D3D11_FILL_SOLID;
        rasterizerdesc.CullMode = D3D11_CULL_BACK;
        Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
    }

    void ReleaseRasterizerState()
    {
        if (RasterizerState) { RasterizerState->Release(); RasterizerState = nullptr; }
    }

    void Release()
    {
        if (RasterizerState) RasterizerState->Release();
        if (VertexBufferSphere) VertexBufferSphere->Release();
        DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);
        ReleaseFrameBuffer();
        ReleaseDeviceAndSwapChain();
    }

    void SwapBuffer()
    {
        SwapChain->Present(1, 0);
    }

    void CreateShader()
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
        };

        Device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &SimpleInputLayout);
        Stride = sizeof(FVertexSimple);

        vertexshaderCSO->Release();
        pixelshaderCSO->Release();
    }

    void ReleaseShader()
    {
        if (SimpleInputLayout) { SimpleInputLayout->Release(); SimpleInputLayout = nullptr; }
        if (SimplePixelShader) { SimplePixelShader->Release(); SimplePixelShader = nullptr; }
        if (SimpleVertexShader) { SimpleVertexShader->Release(); SimpleVertexShader = nullptr; }
    }

    ID3D11Buffer* CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth)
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

    void ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer)
    {
        if (vertexBuffer) vertexBuffer->Release();
    }

    // 상수 버퍼
    struct FConstants
    {
        FVector Offset;
        float Scale;
        FVector Rotation; //회전
        float Padding; 
    };

    void CreateConstantBuffer()
    {
        D3D11_BUFFER_DESC constantbufferdesc = {};
        constantbufferdesc.ByteWidth = sizeof(FConstants);
        constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC;
        constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        Device->CreateBuffer(&constantbufferdesc, nullptr, &ConstantBuffer);
    }

    void ReleaseConstantBuffer()
    {
        if(ConstantBuffer) { ConstantBuffer->Release(); ConstantBuffer = nullptr; }
    }

    void UpdateConstant(FVector Offset, float Scale, FVector Rotation)
    {
        if (ConstantBuffer)
        {
            D3D11_MAPPED_SUBRESOURCE constantbufferMSR;
            DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constantbufferMSR);
            FConstants* constants = (FConstants*)constantbufferMSR.pData;
            {
                constants->Offset = Offset;
                constants->Scale = Scale;
                constants->Rotation = Rotation;
            }
            DeviceContext->Unmap(ConstantBuffer, 0);
        }
    }
};

void UBall::RenderPrimitive(URenderer& renderer)
{
    renderer.UpdateConstant(Location, Radius, Rotation);
    renderer.RenderPrimitive(renderer.VertexBufferSphere, renderer.NumVerticesSphere);
}


struct BallManager
{
    UPrimitive** Data = nullptr;
    int Size = 0;
    int Capacity = 0;

    void Init(int initialCapacity)
    {
        Capacity = initialCapacity;
        Size = 0;
        Data = new UPrimitive * [Capacity];
        for (int i = 0; i < Capacity; ++i) Data[i] = nullptr;
    }

    void Expand()
    {
        int newCapacity = (Capacity == 0) ? 16 : Capacity * 2;
        UPrimitive** newData = new UPrimitive * [newCapacity];

        for (int i = 0; i < Size; ++i)
        {
            newData[i] = Data[i]; 
        }

        delete[] Data;

        Data = newData;
        Capacity = newCapacity;
    }

    void Add(UPrimitive* ball)
    {
        if (Size >= Capacity)
        {
            Expand();
        }
        Data[Size++] = ball;
    }

    void RemoveBall(int index)
    {
        if (index < 0 || index >= Size) return;


        Data[index] = Data[Size - 1];
        Data[Size - 1] = nullptr;
        Size--;
    }

    void Release()
    {
        for (int i = 0; i < Size; ++i)
        {
            if (Data[i]) delete Data[i];
        }

        delete[] Data;
        Data = nullptr;
        Size = 0;
        Capacity = 0;
    }
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    WCHAR WindowClass[] = L"JungleWindowClass";
    WCHAR Title[] = L"Game Tech Lab";
    WNDCLASSW wndclass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };
    RegisterClassW(&wndclass);

    HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1024, 1024,
        nullptr, nullptr, hInstance, nullptr);

    URenderer renderer;
    renderer.Create(hWnd);
    renderer.CreateShader();
    renderer.CreateConstantBuffer();
    renderer.CreateSphereBuffer();

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplWin32_Init((void*)hWnd);
    ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

    BallManager ballMng;
    ballMng.Init(2000); 

    int TargetBallCount = 5;
    bool bIsExit = false;
    bool bEnableGravity = false;

    const int targetFPS = 60;
    const double targetFrameTime = 1000.0 / targetFPS;
    LARGE_INTEGER frequency, startTime, endTime;
    QueryPerformanceFrequency(&frequency);

    while (bIsExit == false)
    {
        QueryPerformanceCounter(&startTime);

        MSG msg;
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT) bIsExit = true;
        }
        if (bIsExit) break;

        int currentCount = ballMng.Size;

		// 볼 추가 및 제거
        while (currentCount < TargetBallCount)
        {
            ballMng.Add(new UBall());
            currentCount++;
        }

        while (currentCount > TargetBallCount && currentCount > 0)
        {
            int removeIndex = rand() % currentCount;

            delete ballMng.Data[removeIndex];

            ballMng.RemoveBall(removeIndex);

            currentCount--;
        }

        // 중력 업데이트
        FVector gravity(0.0f, -0.001f, 0.0f);

        for (int i = 0; i < ballMng.Size; ++i)
        {
            UBall* ball = (UBall*)ballMng.Data[i];
            if (bEnableGravity) ball->ApplyVelocity(gravity);
            ball->UpdatePrimitive(0.0f);
        }

        // 충돌 업데이트
        for (int i = 0; i < ballMng.Size; ++i)
        {
            for (int j = i + 1; j < ballMng.Size; ++j)
            {
                ballMng.Data[i]->HandleCollision(ballMng.Data[j]);
            }
        }

        // 분할 및 소멸
        if (UBall::bEnableSplit)
        {
            int processCount = ballMng.Size;

            for (int i = 0; i < processCount; ++i)
            {
                UBall* ball = (UBall*)ballMng.Data[i];
                if (!ball) continue;

                if (ball->HitCount >= 10)
                {
                    float newRadius = ball->Radius * 0.5f;

                    if (newRadius < 0.03f)
                    {
                        delete ball;
                        ballMng.RemoveBall(i);

                        i--;
                        processCount--;
                    }
                    else
                    {
						// 기존 공 크기 조정
                        ball->Radius = newRadius;
                        ball->Mass = newRadius;
                        ball->HitCount = 0;

						// 새 공 생성
                        UBall* newBall = new UBall();
                        newBall->Radius = newRadius;
                        newBall->Mass = newRadius;
                        newBall->HitCount = 0;
                        newBall->Location = ball->Location + FVector(newRadius * 2.1f, 0, 0);
                        newBall->Velocity = ball->Velocity * -1.0f;

                        ballMng.Add(newBall);
                    }
                }
            }
            TargetBallCount = ballMng.Size;
        }

        // 렌더링
        renderer.Prepare();
        renderer.PrepareShader();

        for (int i = 0; i < ballMng.Size; ++i)
        {
            ballMng.Data[i]->RenderPrimitive(renderer);
        }

        if (FInput::IsKeyPressed(EKeyCode::Equals))
        {
            TargetBallCount++;
        }
        else if (FInput::IsKeyPressed(EKeyCode::Minus))
        {
            TargetBallCount--;
            if (TargetBallCount < 0) TargetBallCount = 0;
        }

        //Imgui 설정
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Control Pannel");

        ImGui::Text("Total Balls: %d", ballMng.Size);

        if (ImGui::InputInt("Number of Balls", &TargetBallCount))
        {
            if (TargetBallCount < 0) TargetBallCount = 0;
        }

        ImGui::Separator();
        ImGui::Separator();
        ImGui::Checkbox("Enable Gravity", &bEnableGravity);
        ImGui::Checkbox("Enable Rotation", &UBall::bEnableRotation);
        ImGui::Checkbox("Enable Split & Vanish", &UBall::bEnableSplit);

        ImGui::End();

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        renderer.SwapBuffer();

        FInput::UpdateKeyStates();

        do
        {
            Sleep(0);
            QueryPerformanceCounter(&endTime);
            double elapsedTime = (endTime.QuadPart - startTime.QuadPart) * 1000.0 / frequency.QuadPart;
            if (elapsedTime >= targetFrameTime) break;
        } while (true);
    }

    // 종료
    ballMng.Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    return 0;
}