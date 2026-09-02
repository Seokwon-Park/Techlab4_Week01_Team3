#include "GameOverState.h"
#include "WidgetBase.h"
#include "FontManager.h"

#include <iostream>

GameOverState::GameOverState()
{
	Widget = nullptr;
}

GameOverState::~GameOverState()
{
}

void GameOverState::Init()
{
	std::cout << "this is GameOver" << std::endl;

	Widget = new WidgetBase();

	std::vector<TextBlockData> GameOverData = {
		{L"Game Over Stage", 0, 0},
	};

	Widget->Init(GameOverData);
}

void GameOverState::Update(float t)
{
}

void GameOverState::Render(URenderer& renderer)
{
	if (!Widget) return;

	//위젯에 렌더 전달
	Widget->Render(FontManager::GetInstance().GetTextRenderer());
}

void GameOverState::Exit()
{
	if (Widget)
	{
		Widget->Release();
	}
}

void GameOverState::Pause(bool pPause)
{
}
