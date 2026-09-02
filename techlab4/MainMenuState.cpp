#include "MainMenuState.h"
#include <iostream>

#include "URenderer.h"
#include "GameManager.h"

MainMenuState::MainMenuState()
{}

MainMenuState::~MainMenuState()
{}

void MainMenuState::Init(URenderer& renderer)
{
	UAudioSystem::PlayBGM("Title");
}

void MainMenuState::Update(float t)
{
	
}

void MainMenuState::Render(URenderer & renderer)
{
	renderer.PrepareBGShader();

	renderer.RenderBG(renderer.VertexBufferBG, renderer.NumVerticesQuad, GameManager::GetTexture("Title"));
}

void MainMenuState::Exit()
{}

void MainMenuState::Pause(bool pPause)
{}
