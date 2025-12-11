#pragma once
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

struct EngineSettings
{
	// Common
	bool debug_mode{ false };

	// Loop control
	bool pause{ false };
	bool on_focus{ true };
	bool pause_on_focus_out{ false };
	bool resume_on_focus_recover{ false };
	float fixed_update_interval{ 0.0166667f };
};

DOGE_NAMESPACE_END