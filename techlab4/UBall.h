#pragma once

#include "UPrimitive.h"
#include <cstdlib>
#include <cmath>
#include "Bar.h"
#include "UBrick.h"

enum class EBallState
{
    Wait,
    Play
};

class APlayer;

class UBall : public UPrimitive
{
public:
    FVector Location;
    FVector Velocity;
	FVector Scale;
    float Radius;
    float Mass;
    static int TotalNumBalls;
    UBar* LaunchAngleArrow;

    const float leftBorder = -800.0f;
    const float rightBorder = 800.0f;
    const float topBorder = 450.0f;
    const float bottomBorder = -450.0f;

    FVector Rotation;
    FVector AngularVelocity;

    FVector Color;

    static bool bEnableRotation;
    static bool bEnableSplit;

    int HitCount;

    UBall();
    UBall(const FVector& inLocation, const FVector& inVelocity);
    virtual ~UBall();

    void UpdatePrimitive(float t) override;
    void RenderPrimitive(URenderer& renderer) override;
    bool HandleCollision(UPrimitive* other) override;
    void ApplyVelocity(const FVector& v) override;

	bool HandleCollisionWithBall(UBall* otherBall);
	bool HandleCollisionWithBar(UBar* bar);
	bool HandleCollisionWithBrick(UBrick* brick);

    inline void SetState(EBallState InState) { State = InState; }
    void SetBallOwner(APlayer* player) { BallOwner = player; }
    APlayer* GetBallOwner() { return BallOwner; }
private:
    APlayer* BallOwner = nullptr;

    EBallState State = EBallState::Play;

};