#pragma once

#include "UPrimitive.h"
#include <cstdlib>
#include <cmath>

class APlayer;
class UBrick : public UPrimitive
{
public:
    FVector Location;
    FVector Rotation;
	FVector velocity;
    FVector Scale;
    float Width;
    float Height;

    APlayer* LastHitPlayer;

    int BrickLife;
    int Type;

    float MaxX;
    float MinX;
    float MaxY;
    float MinY;

    UBrick();
    UBrick(const FVector& inLocation, float width, float height, int type);
    virtual ~UBrick();

    void UpdatePrimitive(float t) override;
    void RenderPrimitive(URenderer& renderer) override;
    bool HandleCollision(UPrimitive* other) override;
    void ApplyVelocity(const FVector& v) override;

    void SetCracked(FTexture2D* Texture) { Cracked = Texture; }
private:
    FTexture2D* Cracked;
};
