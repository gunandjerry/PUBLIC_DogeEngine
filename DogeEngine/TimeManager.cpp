#include "TimeManager.h"
#include "Core.h"

DOGE_NAMESPACE_BEGIN

TimeManager::TimeManager()
{
	InitTime();
}
TimeManager::~TimeManager()
{

}

void TimeManager::InitTime()
{
	QueryPerformanceFrequency(&qpc_frequency);
	QueryPerformanceCounter(&qpc_cur_count);
	QueryPerformanceCounter(&qpc_pre_count);
	delta_time = 0;

	debug_update_count_per_second = 0;
	debug_update_count_of_current_frame = 0;
}
void TimeManager::UpdateTime()
{
	qpc_pre_count = qpc_cur_count;
	QueryPerformanceCounter(&qpc_cur_count);

	// float 변환 안 해주면 소수점 자리 절삭되면서 실제 deltaTime보다 작은 값이 담기니 주의
	delta_time = (float)(qpc_cur_count.QuadPart - qpc_pre_count.QuadPart) / (float)(qpc_frequency.QuadPart);

	static float elapsedTime = 0;
	elapsedTime += delta_time;
	if (elapsedTime >= 1.0f)
	{
		elapsedTime -= 1.0f;
		debug_update_count_per_second = debug_update_count_of_current_frame;
		debug_update_count_of_current_frame = 0;
	}
}

void TimeManager::Debug_AddUpdateCount()
{
	++debug_update_count_of_current_frame;
}

void TimeManager::SetDeltaTime(float _deltaTime)
{
	delta_time = _deltaTime;
}





float TimeManager::GetActualDeltaTime()
{
	TimeManager& tm = Core::GetInstance().GetTimeManager();

	if (tm.get_time_return_zero == true) return 0.0f;
	return tm.delta_time;
}

float TimeManager::GetActualFixedDeltaTime()
{
	TimeManager& tm = Core::GetInstance().GetTimeManager();

	if (tm.get_time_return_zero == true) return 0.0f;
	return Core::GetInstance().GetFixedUpdateInterval();
}

float TimeManager::GetDeltaTime()
{
	TimeManager& tm = Core::GetInstance().GetTimeManager();

	if (tm.get_time_return_zero == true) return 0.0f;
	return tm.delta_time * tm.speed_mult;
}
float TimeManager::GetFixedDeltaTime()
{
	TimeManager& tm = Core::GetInstance().GetTimeManager();

	if (tm.get_time_return_zero == true) return 0.0f;
	return Core::GetInstance().GetFixedUpdateInterval() * tm.speed_mult;
}
void TimeManager::SetSpeedMult(float mult)
{
	Core::GetInstance().GetTimeManager().speed_mult = mult;
}


float TimeManager::GetFrameRate()
{
	return 1.0f / delta_time;
}
long long TimeManager::GetUpdateCountPerSecond()
{
	return debug_update_count_per_second;
}

DOGE_NAMESPACE_END