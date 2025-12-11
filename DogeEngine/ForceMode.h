#pragma once
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

enum class ForceMode
{
	// 질량 고려
	Force, // deltaTime동안 가해지는 힘 (Force / deltaTime)
	Impulse, // 단위 시간동안 가해지는 힘의 합 (Force)

	// 질량 무시
	Acceleration, // deltaTime동안 가해지는 힘 (Force / deltaTime)
	VelocityChange // 단위 시간동안 가해지는 힘의 합 (Force)
};

DOGE_NAMESPACE_END

using ForceMode = DogeEngine::ForceMode;