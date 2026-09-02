#include "Player.h"
#include "Input.h"
#include "Random.h"
#include "GameManager.h"

APlayer::APlayer()
{
	bar = new UBar();
}

APlayer::~APlayer()
{
}

void APlayer::Update(float dt)
{
	if (HP <= 0)
	{
		GameManager::GetInstance().ChangeState(EGameState::GameOver);
		return;
	}

	for (auto Ball : OwnBalls)
	{
		Ball->Location = bar->Location + Ball->Radius * PlayerID;
	}

	if (FInput::IsKeyDown(UpKey))
	{
		if (bar->Location.y + bar->Scale.y / 2 > 450) return;
		bar->ApplyVelocity(FVector(0.0f, Speed, 0.0f));
	}
	if (FInput::IsKeyDown(DownKey))
	{
		if (bar->Location.y - bar->Scale.y / 2 < -450) return;
		bar->ApplyVelocity(FVector(0.0f, -Speed, 0.0f));
	}

	if (FInput::IsKeyPressed(LaunchKey))
	{
		while (!OwnBalls.empty())
		{
			UBall* ball = OwnBalls.back();
			ball->SetState(EBallState::Play);
			ball->Velocity = FVector(URandom::GetFloat(20.0f, 30.0f), URandom::GetFloat(-30.0f, 30.0f), 0.0f) * PlayerID;
			OwnBalls.pop_back();
		}
	}
}

void APlayer::ResetBall(UBall* Ball)
{
	Ball->SetState(EBallState::Wait);
	Ball->Velocity = FVector();
	
	OwnBalls.push_back(Ball);
}
