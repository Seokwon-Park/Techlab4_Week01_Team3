#include "PlayState.h"
#include "GameManager.h"
#include "EGameState.h"

#include <iostream>

PlayState::PlayState()
{
}

PlayState::~PlayState()
{}

void PlayState::Init(URenderer& renderer)
{
	std::cout << "this is PlayState" << std::endl;

	FTexture2DData data;
	data.LoadFromFile("brick.jpg");

	auto result = renderer.CreateTexture2D(data);
	ballMng.Init(10);
	brickMng.Init(500);
	int TargetBallCount = 2;
	bool blsExit = false;
	bool bEnableGravity = false;
	playerSpeed = 1000.0f;
	player1.Setup(EKeyCode::W, EKeyCode::S, playerSpeed, 0);
	player1.bar->Location = FVector(-700.0f, 0.0f, 0.0f);
	player1.bar->Texture = result;
	player2.Setup(EKeyCode::Up, EKeyCode::Down, playerSpeed, 1);
	player2.bar->Location = FVector(700.0f, 0.0f, 0.0f);
	player2.bar->Texture = result;

	ballMng.Add(new UBall({ -600.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f }));
	ballMng.Add(new UBall({ 600.0f, 0.0f, 0.0f }, { -3.0f, 0.0f, 0.0f }));

	//TODO:: 맵 추가후 벽돌맵 하드코딩 수정
		for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 5; j++)
		{
			float x = -200.0f + j * 100.0f;
			float y = -300.0f + i * 150.0f;
			UBrick* brick = new UBrick({ x, y, 0.0f }, 50.0f, 100.0f, 3);
			brickMng.Add(brick);
		}
	}

}

void PlayState::Update(float t)
{
		for (int i = 0; i < ballMng.Size; ++i)
	{
		UBall* ball = (UBall*)ballMng.Data[i];
		ball->UpdatePrimitive(t);
	}
	player1.Update(t / 1000.0f);
	player2.Update(t / 1000.0f);
	UParticleSystem::Update(t / 1000.0f);
	// 충돌 업데이트
	for (int i = 0; i < ballMng.Size; ++i)
	{
		for (int j = i + 1; j < ballMng.Size; ++j)
		{
			ballMng.Data[i]->HandleCollision(ballMng.Data[j]);
		}
		ballMng.Data[i]->HandleCollision(player1.bar);
		ballMng.Data[i]->HandleCollision(player2.bar);
	}
	for (int i = 0; i < brickMng.Size; ++i)
	{
		for (int j = 0; j < ballMng.Size; ++j)
		{
			ballMng.Data[j]->HandleCollision(brickMng.Data[i]);
		}
		if (dynamic_cast<UBrick*>(brickMng.Data[i])->BrickLife <= 0)
		{
			delete brickMng.Data[i];
			brickMng.RemovePrimitive(i);
			i--;
		}
	}
	std::cout << "playstate update" << std::endl;

}

void PlayState::Render(URenderer &renderer)
{
	renderer.Prepare();
	renderer.PrepareShader();
	player1.bar->RenderPrimitive(renderer);
	player2.bar->RenderPrimitive(renderer);
	UParticleSystem::Render(renderer);
	for (int i = 0; i < brickMng.Size; ++i)
	{
		brickMng.Data[i]->RenderPrimitive(renderer);
	}
	for (int i = 0; i < ballMng.Size; ++i)
	{
		ballMng.Data[i]->RenderPrimitive(renderer);
	}
	std::cout << "playstate render" << std::endl;
}

void PlayState::Exit()
{
	ballMng.Release();
	brickMng.Release();
}

void PlayState::Pause(bool pPause)
{}

//GameManager에게 ChangeState를 호출하는 예시 함수
void PlayState::CallChangeState()
{
	//게임 오버로 스테이트를 바꾸는 호출 방법
	GameManager::GetInstance().ChangeState(EGameState::GameOver);
}

