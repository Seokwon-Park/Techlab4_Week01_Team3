#include "MainMenuState.h"
#include <iostream>

#include "Input.h"
#include "KeyCode.h"
#include "WidgetBase.h"
#include "FontManager.h"
#include "TextBlock.h"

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

void MainMenuState::Render(URenderer& renderer)
{
	if (!Widget) return;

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
