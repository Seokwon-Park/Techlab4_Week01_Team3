#include "UBall.h"
#include "URenderer.h"

int UBall::TotalNumBalls = 0;
bool UBall::bEnableRotation = true;
bool UBall::bEnableSplit = false;

UBall::UBall()
{
    Radius = 40.0f;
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

UBall::UBall(const FVector& inLocation, const FVector& inVelocity, float inRadius)
{
    Location = inLocation;
    Velocity = inVelocity;
    Radius = inRadius;
    Mass = inRadius;

    Rotation = FVector(0, 0, 0);

    float rotSpeed = 0.1f;
    AngularVelocity.x = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.y = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;
    AngularVelocity.z = ((rand() % 100) / 50.0f - 1.0f) * rotSpeed;

    HitCount = 0;
    TotalNumBalls++;
}

UBall::~UBall()
{
    TotalNumBalls--;
}

void UBall::UpdatePrimitive(float t)
{
    Location = Location + Velocity;

    if (bEnableRotation)
    {
        Rotation = Rotation + AngularVelocity;
    }

    float restitution = 1.0f;

    if (Location.x < leftBorder + Radius)
    {
        Location.x = leftBorder + Radius;
        Velocity.x *= -restitution;
    }
    else if (Location.x > rightBorder - Radius)
    {
        Location.x = rightBorder - Radius;
        Velocity.x *= -restitution;
    }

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
    renderer.UpdateConstant(Location, Rotation, Scale);
    renderer.RenderPrimitive(renderer.VertexBufferSphere, renderer.NumVerticesSphere);
}

bool UBall::HandleCollision(UPrimitive* other)
{
    if (UBall* otherBall = dynamic_cast<UBall*>(other))
    { 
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
    }
 
    return false;
}

void UBall::ApplyVelocity(const FVector& v)
{
    Velocity = Velocity + v;
}