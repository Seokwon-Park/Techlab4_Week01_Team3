#include "UBrick.h"
#include "UBall.h"
#include "URenderer.h"


UBrick::UBrick()
{
	// TODO: 기본 벽돌 크기 및 타입 설정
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
	Location = inLocation;
	Width = width;
	Height = height;
	Type = type;
	BrickLife = 1;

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
}

void UBrick::UpdatePrimitive(float t)
{
	// TODO: BrickLife 확인 후 벽돌 상태 업데이트
}

void UBrick::RenderPrimitive(URenderer& renderer)
{
	renderer.UpdateConstant(Location, Rotation, Scale);
	renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad);
}

bool UBrick::HandleCollision(UPrimitive* other)
{
	// TODO : Ball-Brick 충돌 처리 구현
	UBall* otherBall = dynamic_cast<UBall*>(other);
	if (!otherBall) return false;

	// TODO: Ball이 Brick과 충돌 시 해당 함수 호출, BrickLife 감소, Ball 반사 처리
	return false;
}

void UBrick::ApplyVelocity(const FVector& v)
{
	velocity = v;
}