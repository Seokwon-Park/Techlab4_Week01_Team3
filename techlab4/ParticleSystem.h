#pragma once

#include <vector>

#include "FVector.h"
#include "URenderer.h"

struct FParticle
{
    FVector Position;
    FVector Velocity;

    FVector Color;

    float Size;
    float Rotation;

    float Life;
    float MaxLife;

    FTexture2D* texture = nullptr;
};
class UParticleSystem
{
public:
    UParticleSystem(const UParticleSystem&) = delete;
    UParticleSystem& operator=(const UParticleSystem&) = delete;

    static bool Init(int InMaxChannels = 512, unsigned int InFlagBits = 0);
    static void Shutdown();

    static void Update(float deltaTime);
    static void Render(URenderer& renderer);

    static void SpawnBurst(const FVector& SpawnLocation, int ParticleCount, FTexture2D* ParticleTexture);

private:
    UParticleSystem() = default;

    static UParticleSystem* Instance;

    std::vector<FParticle> Particles;
};