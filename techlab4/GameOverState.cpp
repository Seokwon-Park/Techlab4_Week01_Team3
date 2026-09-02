#include "GameOverState.h"

#include <iostream>
#include "GameManager.h"

GameOverState::GameOverState()
{}

GameOverState::~GameOverState()
{}

void GameOverState::Init(URenderer& renderer)
{
	std::cout << "this is GameOver" << std::endl;
	std::cout << ((GameManager::GetInstance().GetWinnerID() == 1) ? "Player 1 " : "Player 2 ") << " Win!\n";
}

void GameOverState::Update(float t)
{}

void GameOverState::Render(URenderer & renderer)
{}

void GameOverState::Exit()
{}

void GameOverState::Pause(bool pPause)
{}
