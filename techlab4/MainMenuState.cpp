#include "MainMenuState.h"
#include <iostream>

MainMenuState::MainMenuState()
{}

MainMenuState::~MainMenuState()
{}

void MainMenuState::Init(URenderer& renderer)
{
	std::cout << "this is MainMenu" << std::endl;
}

void MainMenuState::Update(float t)
{}

void MainMenuState::Render(URenderer & renderer)
{}

void MainMenuState::Exit()
{}

void MainMenuState::Pause(bool pPause)
{}
