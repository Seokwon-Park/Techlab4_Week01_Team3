#include "Player.h"
#include "Input.h"

APlayer::APlayer()
{
	bar = new UBar();
}

void APlayer::Update(float dt)
{
	if(FInput::IsKeyDown(Key1))
	{
		if (bar->Location.y + bar->Scale.y / 2 > 450) return;
		bar->ApplyVelocity(FVector(0.0f, Speed, 0.0f));
	}
	if(FInput::IsKeyDown(Key2))
	{
		if (bar->Location.y - bar->Scale.y / 2 < -450) return;
		bar->ApplyVelocity(FVector(0.0f, -Speed, 0.0f));
	}

	bar->UpdatePrimitive(dt);
}
