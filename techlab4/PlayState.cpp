#include "PlayState.h"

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
	brickMap.LoadMap("map1.txt");
	playerSpeed = 1000.0f;
	player1.Setup(EKeyCode::W, EKeyCode::S, playerSpeed, 0);
	player1.bar->Location = FVector(-700.0f, 0.0f, 0.0f);
	player1.bar->Texture = result;
	player2.Setup(EKeyCode::Up, EKeyCode::Down, playerSpeed, 1);
	player2.bar->Location = FVector(700.0f, 0.0f, 0.0f);
	player2.bar->Texture = result;

	ballMng.Add(new UBall({ -600.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, 0.0f }));
	ballMng.Add(new UBall({ 600.0f, 0.0f, 0.0f }, { -3.0f, 0.0f, 0.0f }));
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
	// 볼끼리 충돌, 볼과 플레이어 충돌
	for (int i = 0; i < ballMng.Size; ++i)
	{
		for (int j = i + 1; j < ballMng.Size; ++j)
		{
			ballMng.Data[i]->HandleCollision(ballMng.Data[j]);
		}
		ballMng.Data[i]->HandleCollision(player1.bar);
		ballMng.Data[i]->HandleCollision(player2.bar);
	}
	// 볼과 벽돌 충돌
	for (int brickRow = 0; brickRow < brickMap.height; ++brickRow)
	{
		for (int brickCol = 0; brickCol < brickMap.width; ++brickCol)
		{
			UBrick* brick = brickMap.GetBrick(brickRow,brickCol);
			if (brick)
			{
				for (int i = 0; i < ballMng.Size; ++i)
				{
					ballMng.Data[i]->HandleCollision(brick);
				}
				if (brick->BrickLife <= 0)
				{
					brickMap.EraseBrick(brickRow, brickCol);
					break;
				}
			}
		}
	}
	//std::cout << "playstate update" << std::endl;

}

void PlayState::Render(URenderer &renderer)
{
	renderer.Prepare();
	renderer.PrepareShader();
	player1.bar->RenderPrimitive(renderer);
	player2.bar->RenderPrimitive(renderer);
	UParticleSystem::Render(renderer);
	for (int brickRow = 0; brickRow < brickMap.height; ++brickRow)
	{
		for (int brickCol = 0; brickCol < brickMap.width; ++brickCol)
		{
			UBrick* brick = brickMap.GetBrick(brickRow, brickCol);
			if (brick)
				brick->RenderPrimitive(renderer);
		}
	}

	for (int i = 0; i < ballMng.Size; ++i)
	{
		ballMng.Data[i]->RenderPrimitive(renderer);
	}
	//std::cout << "playstate render" << std::endl;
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

