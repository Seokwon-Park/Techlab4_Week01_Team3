#pragma once

#include <random>
#include <cstdint>

class URandom
{
public:
	static void Init()
	{
		std::random_device rd;
		randomEngine.seed(rd());
	}

	static int GetInt(int min, int max)
	{
		std::uniform_int_distribution<int> dist(min, max);
		return dist(randomEngine);
	}

	static float GetFloat(float min, float max)
	{
		std::uniform_real_distribution<float> dist(min, max);
		return dist(randomEngine);
	}

private:
	inline static std::mt19937 randomEngine;
};