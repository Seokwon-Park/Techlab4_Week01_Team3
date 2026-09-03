#include "UBall.h"
#include "URenderer.h"
#include "Bar.h"
#include "UBrick.h"
#include "Player.h"
#include "Config.h"

#include "AudioSystem.h"

#include <iostream>

int UBall::TotalNumBalls = 0;
bool UBall::bEnableRotation = true;
bool UBall::bEnableSplit = false;

UBall::UBall()
{
    Radius = Config::Ball::ballRadius;
    Mass = Radius;
    Scale = FVector(Radius, Radius, Radius);
    float range = 0.8f;
    Location.x = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * range;
    Location.y = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * range;
    Location.z = 0.0f;

    float speed = 10.0f;
    Velocity.x = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * speed;
    Velocity.y = ((static_cast<float>(rand()) / RAND_MAX) * 2.0f - 1.0f) * speed;
    Velocity.z = 0.0f;

    Rotation = FVector(0, 0, 0);

    float rotSpeed = 0.1f;
    AngularVelocity.x = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.y = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.z = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;

    HitCount = 0;
    TotalNumBalls++;
}

UBall::UBall(const FVector& inLocation, const FVector& inVelocity)
{
    Radius = Config::Ball::ballRadius;
    Mass = Radius;
    Scale = FVector(Radius, Radius, Radius);
	Location = inLocation;
    LaunchAngleArrow = new UBar;

    float speed = Config::Ball::ballSpeed;
    Velocity.x = inVelocity.x * speed;
    Velocity.y = inVelocity.y * speed;
    Velocity.z = 0.0f;

    Rotation = FVector(0, 0, 0);

    float rotSpeed = 0.1f;
    AngularVelocity.x = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.y = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.z = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    Location = inLocation;

    Rotation = FVector(0, 0, 0);

    HitCount = 0;
    TotalNumBalls++;
}

UBall::~UBall()
{
    delete LaunchAngleArrow;
    TotalNumBalls--;
}

void UBall::UpdatePrimitive(float t)
{
    if (BallOwner->GetPlayerID() == -1)
    {
        Color = FVector(1.0f, 0.15f, 0.25f);
    }
    else
    {
        Color = FVector(0.1f, 0.55f, 1.0f);  
    }

    if (State == EBallState::Wait) return;
    Location = Location + Velocity * t;

    if (bEnableRotation)
    {
        Rotation = Rotation + AngularVelocity;
    }

    float restitution = 1.0f;

    //if (Location.x < leftBorder + Radius)
    //{
    //    Location.x = leftBorder + Radius;
    //    Velocity.x *= -restitution;
    //}
    //else if (Location.x > rightBorder - Radius)
    //{
    //    Location.x = rightBorder - Radius;
    //    Velocity.x *= -restitution;
    //}

    if (Location.y > topBorder - Radius)
    {
        Location.y = topBorder - Radius;
        Velocity.y *= -restitution;
    }
    else if (Location.y < bottomBorder + Radius)
    {
        Location.y = bottomBorder + Radius;
        Velocity.y *= -restitution;
    }
}

void UBall::RenderPrimitive(URenderer& renderer)
{
    renderer.UpdateConstant(Location, Rotation, Scale, Color);
    renderer.RenderPrimitive(renderer.VertexBufferSphere, renderer.NumVerticesSphere, Texture);
}

bool UBall::HandleCollision(UPrimitive* other)
{
    if (State == EBallState::Wait) return false;
    if (UBall* otherBall = dynamic_cast<UBall*>(other))
    { 
        return (HandleCollisionWithBall(otherBall));
    }
    else if (UBar* bar = dynamic_cast<UBar*>(other))
    {
		return (HandleCollisionWithBar(bar));
    }
	else if (UBrick* brick = dynamic_cast<UBrick*>(other))
	{
		return (HandleCollisionWithBrick(brick));
	}
    return false;
}

bool UBall::HandleCollisionWithBall(UBall* otherBall)
{
    if (otherBall->State == EBallState::Wait) return false;
    FVector delta = Location - otherBall->Location;
    float distSqr = LengthSqr(delta);
    float sumRadius = Radius + otherBall->Radius;

    if (distSqr <= sumRadius * sumRadius)
    {
        float dist = sqrtf(distSqr);
        if (dist < 0.0001f) return false;

        FVector normal = delta / dist;
        float overlap = sumRadius - dist;
        FVector correction = normal * (overlap * 0.5f);
        Location = Location + correction;
        otherBall->Location = otherBall->Location - correction;

        FVector relVel = Velocity - otherBall->Velocity;
        float velAlongNormal = Dot(relVel, normal);

        float e = 1.0f;
        float j = -(1.0f + e) * velAlongNormal;
        j /= (1.0f / Mass + 1.0f / otherBall->Mass);

        FVector impulse = normal * j;

        Velocity = Velocity + (impulse / Mass);
        otherBall->Velocity = otherBall->Velocity - (impulse / otherBall->Mass);

        if (bEnableSplit)
        {
            this->HitCount++;
            otherBall->HitCount++;
        }
        return true;
    }
    return (false);
}

bool UBall::HandleCollisionWithBar(UBar* bar)
{
	//TODO: Implement collision detection and response between the ball and the bar
    float closestX = max(bar->MinX, min(Location.x, bar->MaxX));
    float closestY = max(bar->MinY, min(Location.y, bar->MaxY));
    FVector delta = Location - FVector(closestX, closestY, 0);
    float distSqr = LengthSqr(delta);
    if (distSqr <= Radius * Radius)
    {
        //std::cout << "Ball collided with bar!" << std::endl;
        float dist = sqrtf(distSqr);
		if (dist < 0.0001f) return false;
        FVector normal = delta / dist;
        float overlap = Radius - dist;
        FVector correction = normal * overlap;
        Location = Location + correction;
        float velAlongNormal = Dot(Velocity, normal);
        if (velAlongNormal < 0.0f)
        {
            float e = 1.0f;
            Velocity = Velocity - normal * (1.0f + e) * velAlongNormal;
        }
        SetBallOwner(bar->Owner);
        bar->HandleCollision(this);

        UAudioSystem::PlaySFX("BarBall");
        return true;
    }
    else
        return false;
}

bool UBall::HandleCollisionWithBrick(UBrick* brick)
{
    float closestX = max(brick->MinX, min(Location.x, brick->MaxX));
	float closestY = max(brick->MinY, min(Location.y, brick->MaxY));
	FVector delta = Location - FVector(closestX, closestY, 0);
	float distSqr = LengthSqr(delta);
    if (distSqr <= Radius * Radius)
    {
		//std::cout << "Ball collided with Brick!"<<brick->BrickLife << std::endl;
		float dist = sqrtf(distSqr);
        if (dist < 0.0001f) return false;
		FVector normal = delta / dist;
		float overlap = Radius - dist;
		FVector correction = normal * overlap;
		Location = Location + correction;
		float velAlongNormal = Dot(Velocity, normal);
        if (velAlongNormal < 0.0f)
        {
    		float e = 1.0f;
            Velocity = Velocity - normal * (1.0f + e) * velAlongNormal;
        }
		brick->HandleCollision(this);

        UAudioSystem::PlaySFX("BallBrick");
        return true;
    }
    else
        return false;
}

void UBall::ApplyVelocity(const FVector& v)
{
    Velocity = Velocity + v;
}