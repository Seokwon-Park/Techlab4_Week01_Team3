#include "Player.h"
#include "Input.h"

void APlayer::Update(float dt)
{
	if(FInput::IsKeyDown(Key1))
	{
		Primitive->ApplyVelocity(FVector(-Speed, 0.0f, 0.0f));
	}
	if(FInput::IsKeyDown(Key2))
	{
		Primitive->ApplyVelocity(FVector(Speed, 0.0f, 0.0f));
	}

	Primitive->UpdatePrimitive(dt);
}
