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
		Ball->Location = bar->Location + (Config::Bar::barWidth / 2 + Ball->Radius) * PlayerID;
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
		Launch();
	}

	if (!OwnBalls.empty())
	{
		ForceLaunchTimer += dt;
		if (ForceLaunchTimer >= ForceLaunchLimit)
		{
			Launch();
			ForceLaunchTimer = 0.0f;
		}
	}
}

void APlayer::Launch()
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

void APlayer::ResetBall(UBall* Ball)
{
	Ball->SetState(EBallState::Wait);
	Ball->Velocity = FVector();

	Ball->SetBallOwner(this);

	OwnBalls.push_back(Ball);
}

void APlayer::OnDestroyBrick(bool bIsBreaker)
{
	if (bIsBreaker)
	{
		if (Speed < 5000.0f)
			Speed += 500.0f;
		if (bar->Scale.y < 300.0f)
			bar->Scale += FVector(0.0f, 10.0f, 0.0f);
	}
	else
	{
		if (Speed > 5000.0f)
			Speed -= 500.0f;
		if (bar->Scale.y > 100.0f)
			bar->Scale -= FVector(0.0f, 10.0f, 0.0f);
	}
}
