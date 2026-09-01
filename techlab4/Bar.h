#pragma once

#include "UPrimitive.h"
#include "Texture2D.h"

class UBar : public UPrimitive
{
public:
	UBar();
	virtual ~UBar() = default;

	void UpdatePrimitive(float t) override;
	void RenderPrimitive(URenderer& renderer) override;
	bool HandleCollision(UPrimitive* other) override;
	void ApplyVelocity(const FVector& v) override;

	FVector Location;
	FVector Velocity;

	float Width = 20.0f;
	float Height = 100.0f;
	FVector Scale = FVector(Width, Height, 1.0f);

	FTexture2D* Texture = nullptr;

	float MaxX;
	float MinX;
	float MaxY;
	float MinY;
private:
	
};