#pragma once

#include "FVector.h"
#include "Texture2D.h"

class URenderer;

class UPrimitive
{
public:
	virtual ~UPrimitive() {}
	virtual void UpdatePrimitive(float t) = 0;
	virtual void RenderPrimitive(URenderer& renderer) = 0;
	virtual bool HandleCollision(UPrimitive* other) = 0;
	virtual void ApplyVelocity(const FVector& v) = 0;

	void SetTexture(FTexture2D* tex2D) { Texture = tex2D; }

	void SetHandle(int InHandle) { Handle = InHandle; }
	int GetHandle() const { return Handle; }
protected:
	FTexture2D* Texture = nullptr;

private:
	int Handle = -1;
};