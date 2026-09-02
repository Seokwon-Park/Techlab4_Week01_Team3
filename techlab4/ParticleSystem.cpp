#include "ParticleSystem.h"

#include "Random.h"

UParticleSystem* UParticleSystem::Instance = nullptr;

bool UParticleSystem::Init(int InMaxChannels, unsigned int InFlagBits)
{
	if (Instance) return false;
	Instance = new UParticleSystem();
	return true;
}

void UParticleSystem::Update(float deltaTime)
{
	for (auto& p : Instance->Particles)
	{
		p.Life -= deltaTime;

		p.Velocity += FVector(0, -980.0f, 0) * deltaTime;
		p.Position += p.Velocity * deltaTime;
	}

	std::erase_if(Instance->Particles, [](const FParticle& p)
		{
			return p.Life <= 0.0f;
		});
}

void UParticleSystem::Render(URenderer& renderer)
{
	for (auto& p : Instance->Particles)
	{
		renderer.UpdateConstant(p.Position, FVector(0.0f, 0.0f, p.Rotation), FVector(p.Size, p.Size, p.Size));
		renderer.RenderPrimitive(renderer.VertexBufferQuad, renderer.NumVerticesQuad, p.texture);
	}
}

void UParticleSystem::SpawnBurst(const FVector& SpawnLocation, int ParticleCount, FTexture2D* ParticleTexture)
{
	for (int i = 0; i < ParticleCount; ++i)
	{
		float x = URandom::GetFloat(-1.0f, 1.0f);
		float y = URandom::GetFloat(-1.0f, 1.0f);

		FParticle p;
		p.Position = SpawnLocation;
		p.Velocity = FVector(x, y) * URandom::GetFloat(100.0f, 200.0f);
		p.Rotation = URandom::GetFloat(0, 360.0f);
		p.Life = URandom::GetFloat(2.0f, 3.0f);
		p.Size = URandom::GetFloat(5.0f, 20.0f);
		p.texture = ParticleTexture;

		Instance->Particles.push_back(p);
	}
}
