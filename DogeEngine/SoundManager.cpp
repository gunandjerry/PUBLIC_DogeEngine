#include <filesystem>
#include "SoundManager.h"
#include "DebugManager.h"


DOGE_NAMESPACE_BEGIN

SoundManager::SoundManager()
{
	FMOD_RESULT fmod_result;
	fmod_result = FMOD::System_Create(&fmod_system);
	if (fmod_result != FMOD_OK) Debug::LogError("failed to create fmod system.");
	fmod_result = fmod_system->getVersion(&fmod_version);
	if (fmod_result != FMOD_OK) Debug::LogError("failed to create fmod system.");
	fmod_result = fmod_system->init(fmod_channel_count, FMOD_INIT_NORMAL, fmod_extradriverdata);
	if (fmod_result != FMOD_OK) Debug::LogError("failed to create fmod system.");

	fmod_system->getMasterChannelGroup(&master_group);
}

void SoundManager::UpdateFMODSystem()
{
	fmod_system->update();
}

FMOD::Sound* SoundManager::CreateSound(std::wstring_view path)
{
	std::filesystem::path p(path);
	if (std::filesystem::exists(p) == false)
	{
		Debug::LogError("File not found.");
		return nullptr;
	}

	std::string _path;
	_path.assign(path.begin(), path.end());

	FMOD::Sound* sound{ nullptr };
	FMOD_RESULT fr = fmod_system->createSound(_path.c_str(), FMOD_DEFAULT, 0, &sound);

	if (fr != FMOD_RESULT::FMOD_OK)
	{
		Debug::LogError("Failed to create fmod sound.");
		return nullptr;
	}

	return sound;
}

void SoundManager::Play(FMOD::Sound* sound, FMOD::Channel** channel, float volume)
{
	fmod_system->playSound(sound, 0, false, channel);
	(*channel)->setVolume(volume);
}

void SoundManager::SetMasterVolume(float volume)
{
	master_group->setVolume(volume);
}


DOGE_NAMESPACE_END

