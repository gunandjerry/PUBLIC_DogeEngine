#pragma once
#include <string>
#include "DogeDefines.h"
#include "FMODFramework.h"

DOGE_NAMESPACE_BEGIN

class SoundManager
{
	// FMOD
	FMOD::System* fmod_system;
	FMOD::ChannelGroup* master_group{ nullptr };
	int fmod_channel_count = 64;
	unsigned int fmod_version;
	void* fmod_extradriverdata;

public:
	SoundManager();

	void UpdateFMODSystem();

	FMOD::Sound* CreateSound(std::wstring_view path);
	void Play(FMOD::Sound* sound, FMOD::Channel** channel, float volume);

	void SetMasterVolume(float volume);
};

DOGE_NAMESPACE_END