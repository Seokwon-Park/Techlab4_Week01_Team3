#include <windows.h>

#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"

#include "URenderer.h"
#include "UBall.h"
#include "PrimitiveManager.h"
#include "Player.h"
#include "Random.h"
#include "Bar.h"
#include "Input.h"
#include "UBrick.h"
#include "AudioSystem.h"
#include "ParticleSystem.h"
#include "GameManager.h"
#include "FTextRenderer.h"
#include "FGame.h"

#include "GameManager.h"
#include "FontManager.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
    case WM_LBUTTONDOWN:
        FInput::SetMouseButtonDown(EMouseButton::Left, true);
        break;
    case WM_LBUTTONUP:
        FInput::SetMouseButtonDown(EMouseButton::Left, false);
        break;
    case WM_RBUTTONDOWN:
        FInput::SetMouseButtonDown(EMouseButton::Right, true);
        break;
    case WM_RBUTTONUP:
        FInput::SetMouseButtonDown(EMouseButton::Right, false);
        break;
    case WM_MBUTTONDOWN:
        FInput::SetMouseButtonDown(EMouseButton::Middle, true);
        break;
    case WM_MBUTTONUP:
        FInput::SetMouseButtonDown(EMouseButton::Middle, false);
        break;
    case WM_XBUTTONDOWN:
    {
        int Button = GET_XBUTTON_WPARAM(wParam); // XBUTTON1 또는 XBUTTON2 매크로
        if (Button == XBUTTON1)
            FInput::SetMouseButtonDown(EMouseButton::Side1, true);
        else if (Button == XBUTTON2)
            FInput::SetMouseButtonDown(EMouseButton::Side2, true);
        break;
    }

    case WM_XBUTTONUP:
    {
        int Button = GET_XBUTTON_WPARAM(wParam); // XBUTTON1 또는 XBUTTON2 매크로
        if (Button == XBUTTON1)
            FInput::SetMouseButtonDown(EMouseButton::Side1, false);
        else if (Button == XBUTTON2)
            FInput::SetMouseButtonDown(EMouseButton::Side2, false);
        break;
    }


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

#ifdef _DEBUG
int main()
{

    HINSTANCE hInstance = GetModuleHandle(nullptr);

    // 1. Window Class 등록
    WNDCLASS wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"TestWindowClass";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClass(&wc);

    const int width = 1600;
    const int height = 900;

    // 2. Window 생성
    HWND hWnd = CreateWindowEx(
        0,
        wc.lpszClassName,
        L"My Window",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        width,
        height,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hWnd)
        return -1;

    // 3. Window 표시
    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);

    URenderer renderer;
    renderer.Create(hWnd);
    renderer.CreateShader();
    renderer.CreateConstantBuffer();
    renderer.CreateProjectionBuffer();
    renderer.CreateSphereBuffer();
    renderer.CreateQuadBuffer();


    renderer.UpdateProjection(height, (float)width / (float)height);


	/*FTextRenderer textRenderer;
	textRenderer.Initialize(renderer.GetDevice(), renderer.GetDeviceContext(), (float)width, (float)height);*/

    //Font Manager 초기화
    ID3D11Device* TempDevice = renderer.GetDevice();
    ID3D11DeviceContext* TempDeviceContext = renderer.GetDeviceContext();

    //텍스트 렌더러
    FTextRenderer TextRenderer;
    FontManager::GetInstance().SetTextRenderer(&TextRenderer);
    FontManager::GetInstance().SetFntFilePath("Resource\\Text\\TestFont.fnt");
    FontManager::GetInstance().SetSingleFontTextureFilePath("Resource\\Text\\TestFont_0.tga");
    FontManager::GetInstance().Initialize(TempDevice, TempDeviceContext, width, height);


    ////////////////////////////////////////////////////////////////////
    /*FGame FontManager;

    if (!FontManager.Initialize(
        renderer.GetDevice(),
        renderer.GetDeviceContext()))
    {
        MessageBox(
            hWnd,
            L"폰트 초기화 실패: fnt, tga, hlsl 경로를 확인하세요.",
            L"Error",
            MB_OK
        );

        return -1;
    }*/
    //renderer.Prepare();

	/*FontManager.Initialize(renderer.GetDevice(), renderer.GetDeviceContext());*/
	
    ////////////////////////////////////////////////////////////////////////////////

    //renderer에서 아래 항목들을 가져와 TextRenderer에 넣어주기.
    IDXGISwapChain* TempSwapChain = renderer.GetSwapChain();
    ID3D11Texture2D* TempFrameBuffer = renderer.GetFrameBuffer();
    ID3D11RenderTargetView* TempFrameBufferRTV = renderer.GetFrameBufferRTV();
    D3D11_VIEWPORT TempViewportInfo = renderer.GetViewportInfo();

    //게임 매니저에 렌더러 넘겨주기.
    GameManager::GetInstance().SetObjRenderer(&renderer);


    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplWin32_Init((void*)hWnd);
    ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

    PrimitiveManager ballMng;
    ballMng.Init(2000);

    int TargetBallCount = 2;
    bool bIsExit = false;
    bool bEnableGravity = false;

    const int targetFPS = 60;
    const double targetFrameTime = 1000.0 / targetFPS;
    LARGE_INTEGER frequency, startTime, endTime;
    QueryPerformanceFrequency(&frequency);

    FTexture2DData data;
    data.LoadFromFile("brick.jpg");

    auto result = renderer.CreateTexture2D(data);

    UBar bar;
    bar.Location = FVector(-700.0f, 0.0f, 0.0f);
    bar.Texture = result;
    UBar bar2;
    bar2.Location = FVector(700.0f, 0.0f, 0.0f);

    PrimitiveManager brickMng;
    brickMng.Init(500);

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 5; j++)
        {
            float x = -200.0f + j * 100.0f;
            float y = -300.0f + i * 150.0f;
            UBrick* brick = new UBrick({ x, y, 0.0f }, 50.0f, 100.0f, 3);
            brickMng.Add(brick);
        }
    }

    UBall* ball1 = new UBall({ -600.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f });
    ballMng.Add(ball1);
    UBall* ball2 = new UBall({ 600.0f, 0.0f, 0.0f }, { -3.0f, 0.0f, 0.0f });
    ballMng.Add(ball2);

    //UBrick brick1({ -100.0f,0.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick2({ 100.0f,0.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick3({ -100.0f,150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick4({ 100.0f,150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick5({ -100.0f,-150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick6({ 100.0f,-150.0f,0.0f }, 50.0f, 100.0f, 3);

    APlayer player1;
    APlayer player2;
    float Speed = 1000.0f;
    player1.Setup(&bar, EKeyCode::W, EKeyCode::S, Speed, 0);
    player2.Setup(&bar2, EKeyCode::Up, EKeyCode::Down, Speed, 0);

    URandom::Init();
    UAudioSystem::Init();
    UParticleSystem::Init();

    UParticleSystem::SpawnBurst(FVector(0.0f, 0.0f, 0.0f), 20);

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
        //////////////////////////////////////////////////////////////////////////////
        renderer.Prepare();

       /* GameManager::GetInstance().Update(0);


        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        renderer.SwapBuffer();*/

        //////////////////////////////////////////////////////////////////////////////////

        int currentCount = ballMng.Size;
        

        //// 볼 추가 및 제거
        //while (currentCount < TargetBallCount)
        //{
        //    ballMng.Add(new UBall());
        //    currentCount++;
        //}

        //while (currentCount > TargetBallCount && currentCount > 0)
        //{
        //    int removeIndex = rand() % currentCount;
        //    delete ballMng.Data[removeIndex];
        //    ballMng.RemovePrimitive(removeIndex);
        //    currentCount--;
        //}

        // 중력 업데이트
        FVector gravity(0.0f, -0.001f, 0.0f);

        for (int i = 0; i < ballMng.Size; ++i)
        {
            UBall* ball = (UBall*)ballMng.Data[i];
            if (bEnableGravity) ball->ApplyVelocity(gravity);
            ball->UpdatePrimitive(0.0f);
        }

        player1.Update(targetFrameTime / 1000.0f);
        player2.Update(targetFrameTime / 1000.0f);

        UParticleSystem::Update(targetFrameTime / 1000.0f);

        //    // 충돌 업데이트
        /*for (int i = 0; i < ballMng.Size; ++i)
        {
            for (int j = i + 1; j < ballMng.Size; ++j)
            {
                ballMng.Data[i]->HandleCollision(ballMng.Data[j]);
            }
        }

        for (int i = 0; i < brickMng.Size; ++i)
        {
            ballMng.Data[0]->HandleCollision(brickMng.Data[i]);
            ballMng.Data[1]->HandleCollision(brickMng.Data[i]);
        }

        ballMng.Data[0]->HandleCollision(&bar);
        ballMng.Data[0]->HandleCollision(&bar2);
        ballMng.Data[1]->HandleCollision(&bar);
        ballMng.Data[1]->HandleCollision(&bar2);*/

        for (int i = 0; i < brickMng.Size; ++i)
        {
            if (dynamic_cast<UBrick*>(brickMng.Data[i])->BrickLife <= 0)
            {
                delete brickMng.Data[i];
                brickMng.RemovePrimitive(i);
                i--;
            }
        }

        //ballMng.Data[0]->HandleCollision(&brick1);
        //ballMng.Data[0]->HandleCollision(&brick2);
        //ballMng.Data[0]->HandleCollision(&brick3);
        //ballMng.Data[0]->HandleCollision(&brick4);
        //ballMng.Data[0]->HandleCollision(&brick5);
        //ballMng.Data[0]->HandleCollision(&brick6);

        //// 분할 및 소멸
        //if (UBall::bEnableSplit)
        //{
        //    int processCount = ballMng.Size;

        //    for (int i = 0; i < processCount; ++i)
        //    {
        //        UBall* ball = (UBall*)ballMng.Data[i];
        //        if (!ball) continue;

        //        if (ball->HitCount >= 10)
        //        {
        //            float newRadius = ball->Radius * 0.5f;

        //            if (newRadius < 0.03f)
        //            {
        //                delete ball;
        //                ballMng.RemovePrimitive(i);
        //                i--;
        //                processCount--;
        //            }
        //            else
        //            {
        //                ball->Radius = newRadius;
        //                ball->Mass = newRadius;
        //                ball->HitCount = 0;

        //                FVector newLocation = ball->Location + FVector(newRadius * 2.1f, 0, 0);
        //                FVector newVelocity = ball->Velocity * -1.0f;
        //                ballMng.Add(new UBall(newLocation, newVelocity, newRadius));
        //            }
        //        }
        //    }
        //    TargetBallCount = ballMng.Size;
        //}

        //게임 매니저 업데이트
        //Update(t)의 델타 타임은 임시로 0이라고 함.
        GameManager::GetInstance().Update(0);
        GameManager::GetInstance().Render();


        // 렌더링
        //renderer.Prepare();
        //renderer.PrepareShader();

        //bar.RenderPrimitive(renderer);
        //bar2.RenderPrimitive(renderer);

        //UParticleSystem::Render(renderer);

        //for (int i = 0; i < brickMng.Size; ++i)
        //{
        //    brickMng.Data[i]->RenderPrimitive(renderer);
        //}

        ////brick1.RenderPrimitive(renderer);
        ////brick2.RenderPrimitive(renderer);
        ////brick3.RenderPrimitive(renderer);
        ////brick4.RenderPrimitive(renderer);
        ////brick5.RenderPrimitive(renderer);
        ////brick6.RenderPrimitive(renderer);

        //for (int i = 0; i < ballMng.Size; ++i)
        //{
        //    ballMng.Data[i]->RenderPrimitive(renderer);
        //}

        // ImGui 설정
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
        FInput::UpdateInputStates();

        do
        {
            Sleep(0);
            QueryPerformanceCounter(&endTime);
            double elapsedTime = (endTime.QuadPart - startTime.QuadPart) * 1000.0 / frequency.QuadPart;
            if (elapsedTime >= targetFrameTime) break;
        } while (true);
    }
    UAudioSystem::Shutdown();

    delete result;

    // 종료 정리
    ballMng.Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    

    return 0;
}

#else
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    const int width = 1600;
    const int height = 900;

    WCHAR WindowClass[] = L"JungleWindowClass";
    WCHAR Title[] = L"Game Tech Lab";
    WNDCLASSW wndclass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };
    RegisterClassW(&wndclass);

    HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height,
        nullptr, nullptr, hInstance, nullptr);

    URenderer renderer;
    renderer.Create(hWnd);
    renderer.CreateShader();
    renderer.CreateConstantBuffer();
    renderer.CreateProjectionBuffer();
    renderer.CreateSphereBuffer();
    renderer.CreateQuadBuffer();

    renderer.UpdateProjection(height, (float)width / (float)height);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplWin32_Init((void*)hWnd);
    ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

    PrimitiveManager ballMng;
    ballMng.Init(2000);

    int TargetBallCount = 2;
    bool bIsExit = false;
    bool bEnableGravity = false;

    const int targetFPS = 60;
    const double targetFrameTime = 1000.0 / targetFPS;
    LARGE_INTEGER frequency, startTime, endTime;
    QueryPerformanceFrequency(&frequency);

    UBar bar;
    bar.Location = FVector(-700.0f, 0.0f, 0.0f);
    UBar bar2;
    bar2.Location = FVector(700.0f, 0.0f, 0.0f);

    PrimitiveManager brickMng;
    brickMng.Init(500);

    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 5; j++)
        {
            float x = -200.0f + j * 100.0f;
            float y = -300.0f + i * 150.0f;
            UBrick* brick = new UBrick({ x, y, 0.0f }, 50.0f, 100.0f, 3);
            brickMng.Add(brick);
        }
    }

    UBall* ball1 = new UBall({ -600.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f });
    ballMng.Add(ball1);
    UBall* ball2 = new UBall({ 600.0f, 0.0f, 0.0f }, { -3.0f, 0.0f, 0.0f });
    ballMng.Add(ball2);

    //UBrick brick1({ -100.0f,0.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick2({ 100.0f,0.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick3({ -100.0f,150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick4({ 100.0f,150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick5({ -100.0f,-150.0f,0.0f }, 50.0f, 100.0f, 3);
    //UBrick brick6({ 100.0f,-150.0f,0.0f }, 50.0f, 100.0f, 3);

    APlayer player1;
    APlayer player2;
    float Speed = 1000.0f;
    player1.Setup(&bar, EKeyCode::W, EKeyCode::S, Speed, 0);
    player2.Setup(&bar2, EKeyCode::Up, EKeyCode::Down, Speed, 0);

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

        //// 볼 추가 및 제거
        //while (currentCount < TargetBallCount)
        //{
        //    ballMng.Add(new UBall());
        //    currentCount++;
        //}

        //while (currentCount > TargetBallCount && currentCount > 0)
        //{
        //    int removeIndex = rand() % currentCount;
        //    delete ballMng.Data[removeIndex];
        //    ballMng.RemovePrimitive(removeIndex);
        //    currentCount--;
        //}

        // 중력 업데이트
        FVector gravity(0.0f, -0.001f, 0.0f);

        for (int i = 0; i < ballMng.Size; ++i)
        {
            UBall* ball = (UBall*)ballMng.Data[i];
            if (bEnableGravity) ball->ApplyVelocity(gravity);
            ball->UpdatePrimitive(0.0f);
        }

        player1.Update(targetFrameTime / 1000.0f);
        player2.Update(targetFrameTime / 1000.0f);


        //    // 충돌 업데이트
        //    for (int i = 0; i < ballMng.Size; ++i)
        //    {
        //        for (int j = i + 1; j < ballMng.Size; ++j)
        //        {
        //            ballMng.Data[i]->HandleCollision(ballMng.Data[j]);
                    //ballMng.Data[i]->HandleCollision(&brick1);
                    //ballMng.Data[i]->HandleCollision(&brick2);
        //        }
        //    }

        for (int i = 0; i < brickMng.Size; ++i)
        {
            ballMng.Data[0]->HandleCollision(brickMng.Data[i]);
            ballMng.Data[1]->HandleCollision(brickMng.Data[i]);
        }

        bar.UpdateBounds();
        bar2.UpdateBounds();

        ballMng.Data[0]->HandleCollision(&bar);
        ballMng.Data[0]->HandleCollision(&bar2);
        ballMng.Data[1]->HandleCollision(&bar);
        ballMng.Data[1]->HandleCollision(&bar2);

        for (int i = 0; i < brickMng.Size; ++i)
        {
            if (dynamic_cast<UBrick*>(brickMng.Data[i])->BrickLife <= 0)
            {
                delete brickMng.Data[i];
                brickMng.RemovePrimitive(i);
                i--;
            }
        }

        //ballMng.Data[0]->HandleCollision(&brick1);
        //ballMng.Data[0]->HandleCollision(&brick2);
        //ballMng.Data[0]->HandleCollision(&brick3);
        //ballMng.Data[0]->HandleCollision(&brick4);
        //ballMng.Data[0]->HandleCollision(&brick5);
        //ballMng.Data[0]->HandleCollision(&brick6);

        //// 분할 및 소멸
        //if (UBall::bEnableSplit)
        //{
        //    int processCount = ballMng.Size;

        //    for (int i = 0; i < processCount; ++i)
        //    {
        //        UBall* ball = (UBall*)ballMng.Data[i];
        //        if (!ball) continue;

        //        if (ball->HitCount >= 10)
        //        {
        //            float newRadius = ball->Radius * 0.5f;

        //            if (newRadius < 0.03f)
        //            {
        //                delete ball;
        //                ballMng.RemovePrimitive(i);
        //                i--;
        //                processCount--;
        //            }
        //            else
        //            {
        //                ball->Radius = newRadius;
        //                ball->Mass = newRadius;
        //                ball->HitCount = 0;

        //                FVector newLocation = ball->Location + FVector(newRadius * 2.1f, 0, 0);
        //                FVector newVelocity = ball->Velocity * -1.0f;
        //                ballMng.Add(new UBall(newLocation, newVelocity, newRadius));
        //            }
        //        }
        //    }
        //    TargetBallCount = ballMng.Size;
        //}

        // 렌더링
        renderer.Prepare();
        renderer.PrepareShader();

        bar.RenderPrimitive(renderer);
        bar2.RenderPrimitive(renderer);

        for (int i = 0; i < brickMng.Size; ++i)
        {
            brickMng.Data[i]->RenderPrimitive(renderer);
        }

        //brick1.RenderPrimitive(renderer);
        //brick2.RenderPrimitive(renderer);
        //brick3.RenderPrimitive(renderer);
        //brick4.RenderPrimitive(renderer);
        //brick5.RenderPrimitive(renderer);
        //brick6.RenderPrimitive(renderer);

        for (int i = 0; i < ballMng.Size; ++i)
        {
            ballMng.Data[i]->RenderPrimitive(renderer);
        }

        // ImGui 설정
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

        do
        {
            Sleep(0);
            QueryPerformanceCounter(&endTime);
            double elapsedTime = (endTime.QuadPart - startTime.QuadPart) * 1000.0 / frequency.QuadPart;
            if (elapsedTime >= targetFrameTime) break;
        } while (true);
    }

    // 종료 정리
    ballMng.Release();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    return 0;
}

#endif