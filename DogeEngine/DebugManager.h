#pragma once
#include <vector>
#include <mutex>
#include <queue>
#include <thread>
#include <condition_variable>
#include <source_location>
#include "DogeDefines.h"
#include "ILogWriter.h"
#include "LogType.h"

// <To do>
// 1. Windows dump ( mini dump / full dump 분리 )

DOGE_NAMESPACE_BEGIN

class DebugManager
{
	std::vector<ILogWriter*> writers;

	std::queue<LogUnit>* ready_queue{ nullptr };
	std::queue<LogUnit>* write_queue{ nullptr };

	std::queue<LogUnit> queue_1;
	std::queue<LogUnit> queue_2;

	std::atomic<bool> is_running{ true };
	std::mutex ready_mutex;
	std::mutex write_mutex;
	std::condition_variable cv;
	std::thread write_thread;

	std::string default_file_path{ DIR_BIN("MyLog.txt") }; // 파일 패스 설정은 추후 수정
public:
	DebugManager() = delete;
	DebugManager(const DebugManager&) = delete;
	DebugManager(DebugManager&&) = delete;
	DebugManager(bool use_console_writer = true, bool use_file_writer = false);
	~DebugManager();

public:
	static void Log(std::string_view text, LogType type = LogType::Debug, const std::source_location& sl = std::source_location::current());
	static void LogEvent(std::string_view text, const std::source_location& sl = std::source_location::current());
	static void LogAlert(std::string_view text, const std::source_location& sl = std::source_location::current());
	static void LogError(std::string_view text, const std::source_location& sl = std::source_location::current());
	static void LogDebug(std::string_view text, const std::source_location& sl = std::source_location::current());
	static void LogSystem(std::string_view text, const std::source_location& sl = std::source_location::current());

	static void Throw(bool condition, std::string_view text, const std::source_location& sl = std::source_location::current());
	static void Throw(std::string_view text, const std::source_location& sl = std::source_location::current());

private:
	void Write();
	std::string MakeLogString(LogUnit& log);
};

DOGE_NAMESPACE_END

using Debug = DogeEngine::DebugManager;