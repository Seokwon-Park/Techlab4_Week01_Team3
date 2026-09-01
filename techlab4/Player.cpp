#include "Player.h"
#include "Input.h"

void APlayer::Update(float dt)
{
	if(FInput::IsKeyDown(Key1))
	{
		if (Bar->Location.y + Bar->Scale.y / 2 > 450) return;
		Bar->ApplyVelocity(FVector(0.0f, Speed, 0.0f));
	}
	if(FInput::IsKeyDown(Key2))
	{
		if (Bar->Location.y - Bar->Scale.y / 2 < -450) return;
		Bar->ApplyVelocity(FVector(0.0f, -Speed, 0.0f));
	}

	Bar->UpdatePrimitive(dt);
}
