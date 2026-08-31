#pragma once

#include "UPrimitive.h"
#include <cstdlib>
#include <cmath>

class UBall : public UPrimitive
{
public:
    FVector Location;
    FVector Velocity;
    float Radius;
    float Mass;
    static int TotalNumBalls;

    const float leftBorder = -1.0f;
    const float rightBorder = 1.0f;
    const float topBorder = 1.0f;
    const float bottomBorder = -1.0f;

    FVector Rotation;
    FVector AngularVelocity;

    static bool bEnableRotation;
    static bool bEnableSplit;

    int HitCount;

    UBall();
    UBall(const FVector& inLocation, const FVector& inVelocity, float inRadius);
    virtual ~UBall();

    void UpdatePrimitive(float t) override;
    void RenderPrimitive(URenderer& renderer) override;
    bool HandleCollision(UPrimitive* other) override;
    void ApplyVelocity(const FVector& v) override;
};