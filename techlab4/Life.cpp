#include "Life.h"

void ULife::UpdatePrimitive(float t)
{
}

void ULife::RenderPrimitive(URenderer& renderer)
{
    renderer.UpdateConstant(Location, Rotation, Scale, Color);
    renderer.RenderPrimitive(renderer.VertexBufferSphere, renderer.NumVerticesSphere, nullptr);
}

bool ULife::HandleCollision(UPrimitive* other)
{
    return false;
}

void ULife::ApplyVelocity(const FVector& v)
{
}
