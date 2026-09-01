#pragma once

#include <string_view>
#include <fmod.hpp>

class UAudioSystem;

class UAudioClip
{
public:
	UAudioClip();
	~UAudioClip();

	friend class UAudioSystem;
private:
	FMOD::Sound* FMODSound = nullptr;
};