#pragma once
#include <string>
#include "FMODFramework.h"
#include "Component.h"

DOGE_NAMESPACE_BEGIN

class AudioManager : public Component
{
	static constexpr float VOLUME_MAX = 10.0f;

	FMOD::Channel* channel = nullptr;
	FMOD::Sound* currentSound = nullptr;
	float volume = 1.0f;

	bool pause{ false };
	bool mute{ false };

public:
	void SetSound(std::string key, bool loop = false);

	void Play();
	void Play(std::string key, bool loop = false);

	// 현재 채널의 재생을 잠시 중단합니다.
	void Pause();
	// 중단되었던 현재 채널의 재생을 재개합니다.
	void Resume();
	// 채널을 해제하여 재생을 중지합니다. 다시 플레이하려면 Play()를 호출하여 새 채널을 할당받아야 합니다.
	void Stop();

	void SetVolume(float volume);
	float GetVolume() { return volume; }
	void VolumeUp(float amount);
	void VolumeDown(float amount);
	void MuteOn();
	void MuteOff();

	void SetPitch(float pitch);

	bool IsPlaying();

public:
	// 모든 채널에 적용됨.
	void SetMasterVolume(float master_volume);
};

DOGE_NAMESPACE_END

using AudioManager = DogeEngine::AudioManager;