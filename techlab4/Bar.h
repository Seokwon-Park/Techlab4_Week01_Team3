#pragma once

#include "UPrimitive.h"

class UBar : public UPrimitive
{
public:
	UBar() = default;
	virtual ~UBar() = default;

	void UpdatePrimitive(float t) override;
	void RenderPrimitive(URenderer& renderer) override;
	bool HandleCollision(UPrimitive* other) override;
	void ApplyVelocity(const FVector& v) override;

	FVector Location;
	FVector Scale = FVector(20.0f, 100.0f, 1.0f);
	FVector Velocity;
private:
	
};