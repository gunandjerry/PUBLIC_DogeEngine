#include "AudioManager.h"
#include "ResourceManager.h"
#include "Core.h"
#include "SoundManager.h"

DOGE_NAMESPACE_BEGIN

void AudioManager::SetSound(std::string key, bool loop)
{
	if (channel != nullptr) Stop();

	currentSound = ResourceManager::GetSound(key);
	if (loop == true)
	{
		currentSound->setMode(FMOD_LOOP_NORMAL);
	}
	else if (loop == false)
	{
		currentSound->setMode(FMOD_LOOP_OFF);
	}
}

void AudioManager::Play()
{
	if (currentSound != nullptr && pause == true)
	{
		Resume();
		return;
	}

	if (currentSound == nullptr) return;

	Core::GetInstance().GetSoundManager().Play(currentSound, &channel, volume);
}
void AudioManager::Play(std::string key, bool loop)
{
	SetSound(key, loop);
	Play();
}

void AudioManager::Pause()
{
	if (currentSound == nullptr || channel == nullptr) return;
	if (pause == true) return;

	channel->setPaused(true);
	pause = true;
}
void AudioManager::Resume()
{
	if (currentSound == nullptr || channel == nullptr) return;
	if (pause == false) return;

	channel->setPaused(false);
	pause = false;
}
void AudioManager::Stop()
{
	if (currentSound == nullptr || channel == nullptr) return;

	channel->stop();
	channel = nullptr;
	pause = false;
}




void AudioManager::SetVolume(float _volume)
{
	if (volume == _volume) return;

	_volume = _volume > VOLUME_MAX ? VOLUME_MAX : _volume;
	_volume = _volume < 0.0f ? 0.0f : _volume;

	this->volume = _volume;

	if (currentSound == nullptr || channel == nullptr) return;
	channel->setVolume(_volume);
}
void AudioManager::VolumeUp(float amount)
{
	volume = volume + amount > VOLUME_MAX ? VOLUME_MAX : volume + amount;

	if (currentSound == nullptr || channel == nullptr) return;

	channel->setVolume(volume);
}
void AudioManager::VolumeDown(float amount)
{
	volume = volume - amount < 0.0f ? 0.0f : volume - amount;

	if (currentSound == nullptr || channel == nullptr) return;

	channel->setVolume(volume);
}
void AudioManager::MuteOn()
{
	if (currentSound == nullptr || channel == nullptr) return;

	channel->setMute(true);
	mute = true;
}

void AudioManager::MuteOff()
{
	if (currentSound == nullptr || channel == nullptr) return;

	channel->setMute(false);
	mute = false;
}
void AudioManager::SetPitch(float pitch)
{
	if (currentSound == nullptr || channel == nullptr) return;

	channel->setPitch(pitch);
}

bool AudioManager::IsPlaying()
{
	if (currentSound == nullptr || channel == nullptr) return false;

	bool is_playing{ false };
	channel->isPlaying(&is_playing);
	return is_playing;
}

void AudioManager::SetMasterVolume(float master_volume)
{
	Core::GetInstance().GetSoundManager().SetMasterVolume(master_volume);
}

DOGE_NAMESPACE_END