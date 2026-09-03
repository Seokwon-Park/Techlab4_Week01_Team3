#include "UBrick.h"
#include "UBall.h"
#include "URenderer.h"
#include "ParticleSystem.h"
#include "AudioSystem.h"

#include <iostream>


UBrick::UBrick()
{
	// TODO: 기본 벽돌 크기, 타입, 텍스쳐, 효과음 설정
	Location = FVector(0, 0, 0);
	Rotation = FVector(0, 0, 0);
	velocity = FVector(0, 0, 0);
	Type = 1;
	BrickLife = 1;

	Width = 50.0f;
	Height = 100.0f;
	Scale = FVector(Width, Height, 1.0f);

	MaxX = Location.x + Scale.x / 2.0f;
	MinX = Location.x - Scale.x / 2.0f;
	MaxY = Location.y + Scale.y / 2.0f;
	MinY = Location.y - Scale.y / 2.0f;
}

UBrick::UBrick(const FVector& inLocation, float width, float height, int type)
{
	// 벽돌 별 타입에 따라 다른 타입, 텍스쳐,효과음, BrickLife 설정	
	Location = inLocation;
	Width = width;
	Height = height;
	Type = type;
	// TODO: Type에 따라 BrickLife 설정
	BrickLife = Type;

	if (Type == 5)
	{
		Width *= 2;
		Height *= 2;
		Location.x += width / 2.0f;
		Location.y += height / 2.0f;
	}

	Rotation = FVector(0, 0, 0);
	Scale = FVector(Width, Height, 1.0f);

	MaxX = Location.x + Scale.x / 2.0f;
	MinX = Location.x - Scale.x / 2.0f;
	MaxY = Location.y + Scale.y / 2.0f;
	MinY = Location.y - Scale.y / 2.0f;

	Rotation = FVector(0, 0, 0);
	velocity = FVector(0, 0, 0);

}

UBrick::~UBrick()
{
	UParticleSystem::SpawnBurst(Location, 15, Texture);
}

void UBrick::UpdatePrimitive(float t)
{
}

void UBrick::RenderPrimitive(URenderer& renderer)
{
	renderer.UpdateConstant(Location, Rotation, Scale);
	if (BrickLife <= 1)
		renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad, Cracked);
	else
		renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad, Texture);
}

bool UBrick::HandleCollision(UPrimitive* other)
{
	// TODO : Ball-Brick 충돌 처리 구현
	UBall* otherBall = dynamic_cast<UBall*>(other);
	if (!otherBall) return false;
	LastHitPlayer = otherBall->GetBallOwner();
	BrickLife -= 1;
	std::cout << "Block Life: " << BrickLife << '\n';
	return true;
}

void UBrick::ApplyVelocity(const FVector & v)
{
	velocity = v;
}