#include "Bar.h"
#include "URenderer.h"

UBar::UBar()
{
	MaxX = Location.x + Scale.x / 2.0f;
	MinX = Location.x - Scale.x / 2.0f;
	MaxY = Location.y + Scale.y / 2.0f;
	MinY = Location.y - Scale.y / 2.0f;
}

void UBar::UpdatePrimitive(float t)
{
	MaxX = Location.x + Scale.x / 2.0f;
	MinX = Location.x - Scale.x / 2.0f;
	MaxY = Location.y + Scale.y / 2.0f;
	MinY = Location.y - Scale.y / 2.0f;
	Location = Location + Velocity * t;
	Velocity = FVector(); 
}

void UBar::RenderPrimitive(URenderer& renderer)
{
    renderer.UpdateConstant(Location, FVector(),Scale);
	renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad, Texture);
}

bool UBar::HandleCollision(UPrimitive* other)
{
    return false;
}

void UBar::ApplyVelocity(const FVector& v)
{
    Velocity = v;
}

