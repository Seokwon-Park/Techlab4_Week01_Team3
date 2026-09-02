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

void MainMenuState::Init()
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

   

    // 오른쪽의 흰색 사각형
    WhiteRect.Create(
        device,
        55.0f,   // X
        -15.0f,// Y
		0.7f,//z
        110.0f,   // 가로
        50.0f,   // 세로
        DirectX::XMFLOAT4(
            1.0f,
            1.0f,
            1.0f,
            1.0f
        )
    );
    // 왼쪽의 검은색 사각형
    BlackRect.Create(
        device,
        55.0f,  // X
        -15.0f,     // Y
        0.3f,  //z
        105.0f,   // 가로
        43.0f,   // 세로
        DirectX::XMFLOAT4(
            0.0f,
            0.0f,
            0.0f,
            1.0f
        )
    );
}

void MainMenuState::Update(float t)
{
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
            WhiteRect
        );

        RectRenderer.Render(
            context,
            BlackRect
        );

	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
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
