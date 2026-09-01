#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <memory>
#include <fmod.hpp>

#include "AudioClip.h"

#ifdef _DEBUG
#pragma comment(lib, "fmodL_vc.lib")
#else
#pragma comment(lib, "fmod_vc.lib")
#endif

class UAudioSystem
{
public:
	UAudioSystem(const UAudioSystem&) = delete;
	UAudioSystem& operator=(const UAudioSystem&) = delete;

	static bool Initialize(int InMaxChannels = 512, unsigned int InFlagBits = 0);
	static void Shutdown();
	static void Update();

	static void PlaySFX(const UAudioClip* SFXClip, bool bLoop = false, int LoopCount = 0);
	static void PlaySFX(const std::string_view SFXName, bool bLoop = false, int LoopCount = 0);
	static void PlayBGM(const UAudioClip* BGMClip);
	static void PlayBGM(const std::string_view BGMName);
	static void StopBGM();

	static void SetBGMVolume(float Volume);
	static void SetSFXVolume(float Volume);

	static UAudioClip* CreateAudioClip(const std::string_view& FilePath, const std::string_view& Name);
private:
	UAudioSystem() = default;

	static UAudioSystem* Instance;

	FMOD::System* FMODSystem = nullptr;
	FMOD::Channel* BGMChannel = nullptr;
	FMOD::ChannelGroup* SFXGroup = nullptr;

	std::unordered_map<std::string, std::unique_ptr<UAudioClip>> AudioClips;
};
