#pragma once

#include "UPrimitive.h"
#include "URenderer.h"

class ULife : public UPrimitive
{
public:
	void UpdatePrimitive(float t) override;
	void RenderPrimitive(URenderer& renderer) override;
	bool HandleCollision(UPrimitive* other) override;
	void ApplyVelocity(const FVector& v) override;

	FVector Location;
	FVector Rotation;
	FVector Scale;

	FVector Color;
private:
};