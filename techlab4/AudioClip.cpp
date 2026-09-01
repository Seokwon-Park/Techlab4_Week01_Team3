#include "AudioClip.h"

UAudioClip::UAudioClip()
{
}

UAudioClip::~UAudioClip()
{
	if (!FMODSound)
	{
		FMODSound->release();
		FMODSound = nullptr;
	}
}
