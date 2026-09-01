#include "AudioSystem.h"

#include <iostream>

UAudioSystem* UAudioSystem::Instance = nullptr;

bool UAudioSystem::Initialize(int InMaxChannels, unsigned int InFlagBits)
{
	if (Instance) return false;
	Instance = new UAudioSystem();

	FMOD::System* system;

	FMOD_RESULT result = FMOD::System_Create(&system);
	if (result != FMOD_OK)
	{
		std::cout << "Failed To Create Fmod System: " << result << '\n';
		delete Instance;
		Instance = nullptr;
		return false;
	}

	unsigned int Version;
	result = system->getVersion(&Version);
	if (result != FMOD_OK)
		return false;
	else
		std::cout << "FMOD version " << std::hex << Version << '\n';

	result = system->init(InMaxChannels, InFlagBits, nullptr);
	if (result != FMOD_OK)
		return false;

	system->createChannelGroup("SFXGroup", &Instance->SFXGroup);

	Instance->FMODSystem = system;

	return true;
}

void UAudioSystem::Shutdown()
{
	if (!Instance)
		return;

	if (Instance->SFXGroup)
	{
		Instance->SFXGroup->release();
		Instance->SFXGroup = nullptr;
	}

	if (Instance->FMODSystem)
	{
		Instance->FMODSystem->close();
		Instance->FMODSystem->release();
		Instance->FMODSystem = nullptr;
	}

	delete Instance;
	Instance = nullptr;
}

void UAudioSystem::Update()
{
	if (!Instance) return;
	FMOD_RESULT result = Instance->FMODSystem->update();
	if (result != FMOD_OK)
	{
		std::cout << "Error Updating FMOD system: " << result << '\n';
	}
}

void UAudioSystem::PlaySFX(const UAudioClip* SFXClip, bool bLoop, int LoopCount)
{
	if (!Instance) return;
	if (!Instance->SFXGroup) return;

	FMOD::Channel* Channel = nullptr;

	FMOD_RESULT result = Instance->FMODSystem->playSound(SFXClip->FMODSound, Instance->SFXGroup, false, &Channel);
	if (result != FMOD_OK)
	{
		std::cout << "Error playing SFX: " << result << '\n';
		return;
	}

	Channel->setMode(
		bLoop ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF);

	if (bLoop)
		Channel->setLoopCount(LoopCount);
}

void UAudioSystem::PlaySFX(const std::string_view SFXName, bool bLoop, int LoopCount)
{
	auto it = Instance->AudioClips.find(std::string(SFXName));
	if (it != Instance->AudioClips.end())
	{
		PlaySFX(it->second.get(), bLoop, LoopCount);
	}
}

void UAudioSystem::PlayBGM(const UAudioClip* BGMClip)
{
	if (!Instance) return;
	bool bIsPlaying = false;
	FMOD::Channel* channel = Instance->BGMChannel;
	if (channel)
	{
		channel->isPlaying(&bIsPlaying);
		if (bIsPlaying)
		{
			channel->stop();
		}
	}

	FMOD_RESULT result = Instance->FMODSystem->playSound(BGMClip->FMODSound, nullptr, false, &Instance->BGMChannel);
	if (result != FMOD_OK)
	{
		std::cout << "Error playing BGM: " << result << '\n';
		Instance->BGMChannel = nullptr;
		return;
	}

	Instance->BGMChannel->setMode(FMOD_LOOP_NORMAL);
}

void UAudioSystem::PlayBGM(const std::string_view BGMName)
{
	auto it = Instance->AudioClips.find(std::string(BGMName));
	if (it != Instance->AudioClips.end())
	{
		PlayBGM(it->second.get());
	}
}

void UAudioSystem::StopBGM()
{
	if (Instance && Instance->BGMChannel)
	{
		Instance->BGMChannel->stop();
		Instance->BGMChannel = nullptr;
	}
}

void UAudioSystem::SetBGMVolume(float Volume)
{
	if (!Instance || !Instance->BGMChannel)
		return;

	Instance->BGMChannel->setVolume(Volume);
}

void UAudioSystem::SetSFXVolume(float Volume)
{
	if (!Instance || !Instance->SFXGroup)
		return;

	Instance->SFXGroup->setVolume(Volume);
}

UAudioClip* UAudioSystem::CreateAudioClip(const std::string_view& FilePath, const std::string_view& Name)
{
	if (!Instance)
		return nullptr;

	FMOD::System* system = Instance->FMODSystem;
	if (!Instance->FMODSystem)
		return nullptr;

	if (Instance->AudioClips.contains(std::string(Name)))
	{
		std::cout << "AudioClip with name " << Name << " already exist and will be overwritten.\n";
	}

	auto Clip = std::make_unique<UAudioClip>();

	FMOD_RESULT Result =
		system->createSound(
			FilePath.data(),
			FMOD_DEFAULT,
			nullptr,
			&Clip->FMODSound);

	if (Result != FMOD_OK)
	{
		std::cout << "Error creating AudioClip: "
			<< Result << '\n';
		return nullptr;
	}

	UAudioClip* ResultClip = Clip.get();

	Instance->AudioClips[std::string(Name)] = std::move(Clip);

	return ResultClip;
}
