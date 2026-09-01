#include "UBrick.h"
#include "URenderer.h"
#include "UBall.h"

UBrick::UBrick()
{
	Location = FVector(0, 0, 0);
	Rotation = FVector(0, 0, 0);
	Scale = FVector(1, 1, 1);

    MaxX = getMaxX();
    MinX = getMinX();
    MaxY = getMaxY();
    MinY = getMinY();
    Type = 1;
    BrickLife= 1;
}

UBrick::UBrick(const FVector& inLocation, float Width, float Height, int type)
{
    Location = inLocation;
    Rotation = FVector(0, 0, 0);
    Scale = FVector(1, 1, 1);

    MaxX = getMaxX();
    MinX = getMinX();
    MaxY = getMaxY();
    MinY = getMinY();
	Type = type;
	BrickLife = type;


}

UBrick::~UBrick()
{
}

void UBrick::UpdatePrimitive(float t)
{
	//TODO: hit count 확인 후 brick 제거 여부 결정
}

void UBrick::RenderPrimitive(URenderer& renderer)
{
    // TODO : 사각형 렌더링 구현 후 수정
    //renderer.UpdateConstant(Location, Radius, Rotation);
    //renderer.RenderPrimitive(renderer.VertexBufferSphere, renderer.NumVerticesSphere);
}

bool UBrick::HandleCollision(UPrimitive* other)
{
    // TODO: Ball에서 충돌 메시지 받아 처리
    //if (UBall* otherBall = dynamic_cast<UBall*>(other))
    //{
    //    FVector delta = Location - otherBall->Location;
    //    float distSqr = LengthSqr(delta);
    //    float sumRadius = Radius + otherBall->Radius;

    //    if (distSqr <= sumRadius * sumRadius)
    //    {
    //        float dist = sqrtf(distSqr);
    //        if (dist < 0.0001f) return false;

    //        FVector normal = delta / dist;
    //        float overlap = sumRadius - dist;
    //        FVector correction = normal * (overlap * 0.5f);
    //        Location = Location + correction;
    //        otherBall->Location = otherBall->Location - correction;

    //        FVector relVel = Velocity - otherBall->Velocity;
    //        float velAlongNormal = Dot(relVel, normal);

    //        float e = 1.0f;
    //        float j = -(1.0f + e) * velAlongNormal;
    //        j /= (1.0f / Mass + 1.0f / otherBall->Mass);

    //        FVector impulse = normal * j;

    //        Velocity = Velocity + (impulse / Mass);
    //        otherBall->Velocity = otherBall->Velocity - (impulse / otherBall->Mass);

    //        if (bEnableSplit)
    //        {
    //            this->HitCount++;
    //            otherBall->HitCount++;
    //        }
    //        return true;
    //    }
    //    return false;
    //}
    return true;
}

void UBrick::ApplyVelocity(const FVector& v)
{
}

float UBrick::getMaxX() const
{
	return Location.x + Width / 2.0f;
}
float UBrick::getMinX() const
{
	return Location.x - Width / 2.0f;
}
float UBrick::getMaxY() const
{
	return Location.y + Height / 2.0f;
}
float UBrick::getMinY() const
{
	return Location.y - Height / 2.0f;
}