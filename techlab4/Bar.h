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
	FVector Velocity;
private:
	
};