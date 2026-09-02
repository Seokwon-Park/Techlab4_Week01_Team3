#include "MainMenuState.h"
#include <iostream>

#include "URenderer.h"
#include "GameManager.h"
#include "Input.h"

MainMenuState::MainMenuState()
{}

MainMenuState::~MainMenuState()
{}

void MainMenuState::Init(URenderer& renderer)
{
	UAudioSystem::PlayBGM("Title");

	bar = new UBar();
	bar->Scale = FVector(600.0f, 150.0f, 1.0f);
	bar->SetTexture(GameManager::GetTexture("BarSero"));

	menuLocation.resize(2);
	menuLocation[0] = FVector(0.0f, 20.0f, 0.0f);
	menuLocation[1] = FVector(0.0f, -200.0f, 0.0f);
}

void MainMenuState::Update(float t)
{
	bar->Location = menuLocation[currentIx];
	delayCur += t;

	if (FInput::IsKeyPressed(EKeyCode::Space) || FInput::IsKeyPressed(EKeyCode::Enter))
	{
		switch (currentIx)
		{
		case 0:
		{
			GameManager::GetInstance().ChangeState(EGameState::Playing);
			break;
		}
		case 1:
		{
			GameManager::GetInstance().Shutdown();
			break;
		}
		default:
			break;
		}
	}
	if (delayCur < delay)return;
	if (FInput::IsKeyDown(EKeyCode::Down))
	{
		currentIx = currentIx + 1;
		currentIx %= 2;
		delayCur = 0;
	}
	else if (FInput::IsKeyDown(EKeyCode::Up))
	{
		currentIx = currentIx + 3;
		currentIx %= 2;
		delayCur = 0;
	}
}

void MainMenuState::Render(URenderer & renderer)
{
	renderer.PrepareBGShader();

	renderer.RenderBG(renderer.VertexBufferBG, renderer.NumVerticesQuad, GameManager::GetTexture("Title"));

	renderer.PrepareShader();

	bar->RenderPrimitive(renderer);
}

void MainMenuState::Exit()
{}

void MainMenuState::Pause(bool pPause)
{}
