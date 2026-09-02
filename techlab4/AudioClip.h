#pragma once

#include <string_view>
#include <fmod.hpp>

class UAudioSystem;

class FAudioClip
{
public:
	FAudioClip();
	~FAudioClip();

	friend class UAudioSystem;
private:
	FMOD::Sound* FMODSound = nullptr;
};