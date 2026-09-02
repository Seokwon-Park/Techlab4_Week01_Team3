#include "AudioClip.h"

FAudioClip::FAudioClip()
{
}

FAudioClip::~FAudioClip()
{
	if (!FMODSound)
	{
		FMODSound->release();
		FMODSound = nullptr;
	}
}
