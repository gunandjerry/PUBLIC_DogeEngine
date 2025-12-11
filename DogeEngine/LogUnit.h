#pragma once
#include <string>
#include <chrono>
#include "DogeDefines.h"
#include "LogType.h"

DOGE_NAMESPACE_BEGIN

struct LogUnit
{
	LogType type;
	std::chrono::system_clock::time_point time;
	std::string filename;
	int fileline;
	std::string text;

	LogUnit(LogType type, std::chrono::system_clock::time_point&& time, std::string_view filename, unsigned int fileline, std::string_view text) : type(type), time(time), filename(filename), fileline(fileline), text(text) {}
	LogUnit(LogUnit&& other) noexcept = default;
	LogUnit& operator=(LogUnit&& other) noexcept = default;
};

DOGE_NAMESPACE_END