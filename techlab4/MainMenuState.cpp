#include "MainMenuState.h"
#include <iostream>

#include "Input.h"
#include "KeyCode.h"
#include "WidgetBase.h"
#include "FontManager.h"
#include "FTextRenderer.h"
#include "RectRender.h"
#include "RectBuffer.h"

#include <string>

MainMenuState::MainMenuState()
{
}

MainMenuState::~MainMenuState()
{
	if (Widget)
	{
		delete Widget;
		Widget = nullptr;
	}
}

void MainMenuState::Init()
{
	std::cout << "this is MainMenu" << std::endl;
	Widget = new WidgetBase();

	std::vector<TextBlockData> MainMenuData = {
		{L"크레딧", 0, 0},{L">", -22, 0},
		{L"종료", 0, -100},{L">", -22, -100},
		{L"게임시작", 0, 100},{L">", -22, 100}
	};

	Widget->Init(MainMenuData);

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

    // 왼쪽의 검은색 사각형
    BlackRect.Create(
        device,
        0.0f,  // X
        0.0f,     // Y
        -0.5f,  //z
        250.0f,   // 가로
        150.0f,   // 세로
        DirectX::XMFLOAT4(
            0.0f,
            0.0f,
            0.0f,
            1.0f
        )
    );

    // 오른쪽의 흰색 사각형
    WhiteRect.Create(
        device,
        0.0f,   // X
        0.0f,// Y
		-1.0f,//z
        300.0f,   // 가로
        200.0f,   // 세로
        DirectX::XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        )
    );
}

void MainMenuState::Update(float t)
{
	//위젯 위아래 조작
	if (FInput::IsKeyPressed(EKeyCode::W))
	{

	}
	if (FInput::IsKeyPressed(EKeyCode::S))
	{

	}
	//선택
	if (FInput::IsKeyPressed(EKeyCode::Enter))
	{

	}
}



	//if (!Widget) return;
    void MainMenuState::Render(
        URenderer & renderer)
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

        // 1. 사각형을 먼저 그린다.
        RectRenderer.Render(
            context,
            BlackRect
        );

        RectRenderer.Render(
            context,
            WhiteRect
        );


	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
}

void MainMenuState::Exit()
{
}

void MainMenuState::Pause(bool pPause)
{
}
