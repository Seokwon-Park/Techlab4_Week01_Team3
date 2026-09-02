#pragma once

#include "UPrimitive.h"
#include "Texture2D.h"
#include "Config.h"

class APlayer;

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

	APlayer* Owner;

	float Width = Config::Bar::barWidth;
	float Height = Config::Bar::barHeight;
	FVector Scale = FVector(Width, Height, 1.0f);

	FTexture2D* BarHit;

	float MaxX;
	float MinX;
	float MaxY;
	float MinY;
private:
	
};