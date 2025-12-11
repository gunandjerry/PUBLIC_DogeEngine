#pragma once
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

enum class BindingStage { None, Vertex, Pixel, Compute };

struct DataBindingInfo
{
	bool is_binding{ false };
	BindingStage stage{ BindingStage::None };
	uint slot{ 0 };
};

DOGE_NAMESPACE_END