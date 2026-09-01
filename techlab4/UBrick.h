#pragma once

#include "UPrimitive.h"
#include <cstdlib>
#include <cmath>

class UBrick : public UPrimitive
{
public:
    FVector Location;
    FVector Rotation;
    FVector Scale;
    float Width;
    float Height;
    int type;
    float MaxX;
    float MinX;
    float MaxY;
    float MinY;

    int HitCount;

    UBrick();
    UBrick(const FVector& inLocation, float Width, float Height, int type);
    virtual ~UBrick();

    float getMaxX() const;
	float getMinX() const;
	float getMaxY() const;
	float getMinY() const;

    void UpdatePrimitive(float t) override;
    void RenderPrimitive(URenderer& renderer) override;
    bool HandleCollision(UPrimitive* other) override;
    void ApplyVelocity(const FVector& v) override;
};