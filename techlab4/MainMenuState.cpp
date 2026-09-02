#include "MainMenuState.h"
#include <iostream>

#include "Input.h"
#include "KeyCode.h"
#include "WidgetBase.h"
#include "FontManager.h"
#include "TextBlock.h"
#include "FTextRenderer.h"
#include "RectRender.h"
#include "RectBuffer.h"

#include <string>
#include "URenderer.h"
#include "GameManager.h"
#include "Input.h"

	MainMenuState::MainMenuState()
{
	Widget = nullptr;
	SelectCursor = nullptr;
}

MainMenuState::~MainMenuState()
{
	if (Widget)
	{
		delete Widget;
		Widget = nullptr;
	}
}

void MainMenuState::Init(URenderer& renderer)
{
	std::cout << "this is MainMenu" << std::endl;
	Widget = new WidgetBase();

	std::vector<TextBlockData> MainMenuData = {
		//{L"크레딧", 0, 0},
		{L"종료", -50, 0},
		{L"게임시작", -50, 100}
	};

	Widget->Init(MainMenuData);

	//커서는 따로 관리
	TextBlockData CursorData = { L">", -100, 100 };
	SelectCursor = new TextBlock();
	Widget->AddTextBlock(SelectCursor, CursorData);

	ID3D11Device* device =
		FontManager::GetInstance()
		.GetTextRenderer()
		->GetDevice();

	ID3D11DeviceContext* context =
		FontManager::GetInstance()
		.GetTextRenderer()
		->GetDeviceContext();

	// 사각형 렌더러는 한 번만 초기화
	if (!RectRenderer.Initialize(
		device,
		context,
		1600.0f,
		900.0f))
	{
		return;
	}

	UAudioSystem::PlayBGM("Title");
   

    //  흰색 사각형
    WhiteRect1.Create(
        device,
        12.0f,   // X
        85.0f,// Y
		0.7f,//z
        140.0f,   // 가로
        50.0f,   // 세로
        DirectX::XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        )
    );
    // 검은색 사각형
    BlackRect1.Create(
        device,
        12.0f,  // X
        85.0f,     // Y
        0.3f,  //z
        135.0f,   // 가로
        43.0f,   // 세로
        DirectX::XMFLOAT4(
            0.0f,
            0.0f,
            0.0f,
            1.0f
        )
    );

    WhiteRect2.Create(
        device,
        12.0f,   // X
        -15.0f,// Y
        0.7f,//z
        140.0f,   // 가로
        50.0f,   // 세로
        DirectX::XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        )
    );

    // 왼쪽의 검은색 사각형
    BlackRect2.Create(
        device,
        12.0f,  // X
        -15.0f,     // Y
        0.3f,  //z
        135.0f,   // 가로
        43.0f,   // 세로
        DirectX::XMFLOAT4(
            0.0f,
            0.0f,
            0.0f,
            1.0f
        )
    );

	bar = new UBar();
	bar->Scale = FVector(600.0f, 150.0f, 1.0f);
	//bar->SetTexture(GameManager::GetTexture("BarSero"));

	menuLocation.resize(2);
	menuLocation[0] = FVector(0.0f, 20.0f, 0.0f);
	menuLocation[1] = FVector(0.0f, -200.0f, 0.0f);
}

void MainMenuState::Update(float t)
{
    WhiteBlinkTimer += t;

    if (WhiteBlinkTimer >= WhiteBlinkInterval)
    {
        WhiteBlinkTimer = 0.0f;

        IsWhiteRectVisible =
            !IsWhiteRectVisible;
    }

	bar->Location = menuLocation[currentIx];
	delayCur += t;

	if (!Widget) return;
	//위젯 위아래 조작
	if (FInput::IsKeyPressed(EKeyCode::W))
	{
		Widget->UpdateSelectedCursor(1);
		//std::cout << "W" << std::endl;
	}
	if (FInput::IsKeyPressed(EKeyCode::S))
	{
		Widget->UpdateSelectedCursor(-1);
		//std::cout << "S" << std::endl;
	}
	//선택
	if (FInput::IsKeyPressed(EKeyCode::Space))
	{
		Widget->ClickMainMenuSpaceBar();
	}


	if (FInput::IsKeyPressed(EKeyCode::Space) || FInput::IsKeyPressed(EKeyCode::Enter))
	{
		switch (currentIx)
		{
		case 0:
		{
			GameManager::GetInstance().ChangeState(EGameState::Playing);
			break;
		}
		case 1:
		{
			GameManager::GetInstance().Shutdown();
			break;
		}
		default:
			break;
		}
	}
	if (delayCur < delay)return;
	if (FInput::IsKeyDown(EKeyCode::Down))
	{
		currentIx = currentIx + 1;
		currentIx %= 2;
		delayCur = 0;
	}
	else if (FInput::IsKeyDown(EKeyCode::Up))
	{
		currentIx = currentIx + 3;
		currentIx %= 2;
		delayCur = 0;
	}
}



//if (!Widget) return;
void MainMenuState::Render(
	URenderer& renderer)
{
	if (Widget == nullptr)
	{
		return;
	}

	FTextRenderer* textRenderer =
		FontManager::GetInstance()
		.GetTextRenderer();

	if (textRenderer == nullptr)
	{
		return;
	}

	ID3D11DeviceContext* context =
		textRenderer->GetDeviceContext();

	if (context == nullptr)
	{
		return;
	}


	RectRenderer.Render(context, WhiteRect1);
	RectRenderer.Render(context, WhiteRect2);


	RectRenderer.Render(
		context,
		BlackRect1
	);

	RectRenderer.Render(
		context,
		BlackRect2
	);

	renderer.PrepareBGShader();

	renderer.RenderBG(renderer.VertexBufferBG, renderer.NumVerticesQuad, GameManager::GetTexture("Title"));
	
	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());

	renderer.PrepareShader();

	bar->RenderPrimitive(renderer);
}

void MainMenuState::Exit()
{
	if (Widget)
	{
		Widget->Release();
	}
}

void MainMenuState::Pause(bool pPause)
{
}
