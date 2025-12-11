#pragma once
#include "DogeDefines.h"
#include "LogUnit.h"

DOGE_NAMESPACE_BEGIN

class ILogWriter
{
public:
	virtual void Write(std::string_view text) abstract;
};

DOGE_NAMESPACE_END