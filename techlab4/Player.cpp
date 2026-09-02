#include "Player.h"
#include "Input.h"
#include "Random.h"
#include "GameManager.h"

APlayer::APlayer()
{
	bar = new UBar();
	bar->Owner = this;

	bar->SetTexture(GameManager::GetTexture("Bar"));
}

APlayer::~APlayer()
{
}

void APlayer::Update(float dt)
{
	for (auto Ball : OwnBalls)
	{
		Ball->Location = bar->Location + (Config::Bar::barWidth/2 + Ball->Radius) * PlayerID;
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
			float AngleDeg = URandom::GetFloat(30.f, 150.f);       // 30~150도
			float AngleRad = DirectX::XMConvertToRadians(AngleDeg); // 표준 변환 함수 사용

			FVector RandomDir;
			RandomDir.x = sinf(AngleRad);
			RandomDir.y = cosf(AngleRad);
			RandomDir.z = 0.0f;

			ball->Velocity = RandomDir * Config::Ball::ballSpeed * PlayerID;
			OwnBalls.pop_back();
		}
	}
}

void APlayer::ResetBall(UBall* Ball)
{
	Ball->SetState(EBallState::Wait);
	Ball->Velocity = FVector();

	Ball->SetBallOwner(this);

	OwnBalls.push_back(Ball);
}
