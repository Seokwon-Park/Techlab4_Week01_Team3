#pragma once

#include "FVector.h"

class URenderer;

class UPrimitive
{
public:
    virtual ~UPrimitive() {}
    virtual void UpdatePrimitive(float t) = 0;
    virtual void RenderPrimitive(URenderer& renderer) = 0;
    virtual bool HandleCollision(UPrimitive* other) = 0;
    virtual void ApplyVelocity(const FVector& v) = 0;
};