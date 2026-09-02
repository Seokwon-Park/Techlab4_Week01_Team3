#include "GameOverState.h"
#include "WidgetBase.h"
#include "FontManager.h"

#include <iostream>
#include "GameManager.h"

GameOverState::GameOverState()
{
	Widget = nullptr;
}

GameOverState::~GameOverState()
{
}

void GameOverState::Init(URenderer& renderer)
{
	std::cout << "this is GameOver" << std::endl;

	Widget = new WidgetBase();

	std::wstring WinderText = (GameManager::GetInstance().GetWinnerID() == 1) ? L"Player 1 " : L"Player 2 ";

	std::vector<TextBlockData> GameOverData = {
		{L"[WINNER]", -80, 0, 0.f, 330.f, 3.0f},
		{WinderText, -70, 0, 0.f, 220.f, 2.0f},
	};

	Widget->Init(GameOverData);

	std::cout << ((GameManager::GetInstance().GetWinnerID() == 1) ? "Player 1 " : "Player 2 ") << " Win!\n";
}

void GameOverState::Update(float t)
{
	SumTime += t;

	if (SumTime > 3.f)
	{
		GameManager::GetInstance().ChangeState(EGameState::Credit);
	}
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
