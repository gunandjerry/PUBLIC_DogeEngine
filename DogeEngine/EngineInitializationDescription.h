#pragma once
#include <string>
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

struct EngineInitializationDescription
{
	std::wstring window_title{ L"Nobody here but us chicken!" };

	float width{ 1600 };
	float height{ 900 };

	bool debug_mode{ false };
};

DOGE_NAMESPACE_END