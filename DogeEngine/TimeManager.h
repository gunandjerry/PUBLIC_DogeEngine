#pragma once
#include "WinAPIFramework.h"
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class TimeManager
{
	// QPC
	LARGE_INTEGER qpc_frequency = { 0 };
	LARGE_INTEGER qpc_pre_count = { 0 };
	LARGE_INTEGER qpc_cur_count = { 0 };

	long long prev_time;
	long long cur_time;
	float delta_time;

	long long debug_update_count_of_current_frame;
	long long debug_update_count_per_second;

	float speed_mult = 1.0f;
	bool get_time_return_zero = false;


public:
	TimeManager();
	TimeManager(const TimeManager&) = delete;
	TimeManager(TimeManager&&) = delete;
	~TimeManager();

private:
	friend class Core;
	friend class SceneManager;

	void InitTime();
	void UpdateTime();
	void Debug_AddUpdateCount();
	void SetDeltaTime(float _deltaTime);


public:
	// speedMult를 곱하지 않고 실제 경과 시간을 반환
	static float GetActualDeltaTime();
	// speedMult를 곱하지 않고 실제 경과 시간을 반환
	static float GetActualFixedDeltaTime();
	// speedMult를 곱하여 반환 + 플래그에 의해 0을 반환할 수 있음
	static float GetDeltaTime();
	// speedMult를 곱하여 반환 + 플래그에 의해 0을 반환할 수 있음
	static float GetFixedDeltaTime();

	static void SetSpeedMult(float mult);

	float GetFrameRate();
	long long GetUpdateCountPerSecond();
};

DOGE_NAMESPACE_END

using Time = DogeEngine::TimeManager;