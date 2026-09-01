#include "Bar.h"
#include "URenderer.h"

void UBar::UpdatePrimitive(float t)
{
	Location = Location + Velocity * t;
	Velocity = FVector(); 
}

void UBar::RenderPrimitive(URenderer& renderer)
{
    renderer.UpdateConstant(Location, 10.0f, FVector());
    renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad);
}

bool UBar::HandleCollision(UPrimitive* other)
{
    return false;
}

void UBar::ApplyVelocity(const FVector& v)
{
    Velocity = v;
}
