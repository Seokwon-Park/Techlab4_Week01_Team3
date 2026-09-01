#include "GameOverState.h"

#include <iostream>

GameOverState::GameOverState()
{}

GameOverState::~GameOverState()
{}

void GameOverState::Init()
{
	std::cout << "this is GameOver" << std::endl;
}

void GameOverState::Update(float t)
{}

void GameOverState::Render(URenderer & renderer)
{}

void GameOverState::Exit()
{}

void GameOverState::Pause(bool pPause)
{}
