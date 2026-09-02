#include "MainMenuState.h"
#include <iostream>

#include "Input.h"
#include "KeyCode.h"
#include "WidgetBase.h"
#include "FontManager.h"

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
		{"Test", 0, 0},
		{"Test1", 0, -100},
		{"Test2", 0, 100},
		{">", -100, 0},
	};

	Widget->Init(MainMenuData);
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

void MainMenuState::Render(URenderer& renderer)
{
	if (!Widget) return;

	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
}

void MainMenuState::Exit()
{
}

void MainMenuState::Pause(bool pPause)
{
}
