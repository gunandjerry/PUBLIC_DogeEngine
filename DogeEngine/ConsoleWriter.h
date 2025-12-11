#pragma once
#include <iostream>
#include "DogeDefines.h"
#include "ILogWriter.h"

DOGE_NAMESPACE_BEGIN

class ConsoleWriter : public ILogWriter
{
public:
	virtual void Write(std::string_view text) override
	{
		printf("%s\n", text.data());
	}
};

DOGE_NAMESPACE_END