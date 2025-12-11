#include "Core.h"
#include "DebugManager.h"
#include "ConsoleWriter.h"
#include "FileWriter.h"

DOGE_NAMESPACE_BEGIN

DebugManager::DebugManager(bool use_console_writer, bool use_file_writer)
{
	if (use_console_writer) writers.push_back(new ConsoleWriter);
	if (use_file_writer) writers.push_back(new FileWriter(default_file_path));

	ready_queue = &queue_1;
	write_queue = &queue_2;

	write_thread = std::thread(&Debug::Write, this);
}

DebugManager::~DebugManager()
{
	is_running = false;
	cv.notify_all();
	if (write_thread.joinable()) write_thread.join(); // 쓰기 큐에 남은 로그 전부 쓴 뒤에

	for (ILogWriter* writer : writers) // 해제
	{
		delete writer;
	}
}

void DebugManager::Log(std::string_view text, LogType type, const std::source_location& sl)
{
	DebugManager& instance = Core::GetInstance().GetDebugManager();

	std::lock_guard<std::mutex> lock(instance.ready_mutex);
	std::string path = sl.file_name();
	size_t filename_pos = path.find_last_of("/\\");
	if (filename_pos != std::string::npos)
	{
		path = path.substr(filename_pos + 1);
	}

	instance.ready_queue->emplace(type, std::chrono::system_clock::now(), path, sl.line(), text);

	instance.cv.notify_one();
}

void DebugManager::LogEvent(std::string_view text, const std::source_location& sl)
{
	Log(text, LogType::Event, sl);
}

void DebugManager::LogAlert(std::string_view text, const std::source_location& sl)
{
	Log(text, LogType::Alert, sl);
}

void DebugManager::LogError(std::string_view text, const std::source_location& sl)
{
	Log(text, LogType::Error, sl);
}

void DebugManager::LogDebug(std::string_view text, const std::source_location& sl)
{
	Log(text, LogType::Debug, sl);
}

void DebugManager::LogSystem(std::string_view text, const std::source_location& sl)
{
	Log(text, LogType::System, sl);
}

void DebugManager::Throw(bool condition, std::string_view text, const std::source_location& sl)
{
	if (condition == false) return;

	Throw(text, sl);
}

void DebugManager::Throw(std::string_view text, const std::source_location& sl)
{
	std::string _text = std::format("[{}::{}] {}", sl.file_name(), sl.line(), text);
	throw std::exception(_text.c_str());
}

void DebugManager::Write()
{
	while (true)
	{
		std::unique_lock<std::mutex> lock(write_mutex);
		if (write_queue->empty())
		{
			cv.wait(lock, [this]()
					{
						if (is_running == false) return true;
						ready_mutex.lock();
						bool result = !ready_queue->empty();
						ready_mutex.unlock();
						return result;
					});

			ready_mutex.lock();
			std::swap(ready_queue, write_queue);
			ready_mutex.unlock();
		}

		while (!write_queue->empty())
		{
			LogUnit log(std::move(write_queue->front()));
			std::string text = MakeLogString(log);
			write_queue->pop();

			for (ILogWriter* writer : writers)
			{
				writer->Write(text);
			}
		}

		if (is_running == false) break;
	}

	return;
}

std::string DebugManager::MakeLogString(LogUnit& log)
{
	std::string type_text;

	switch (log.type)
	{
	case LogType::Event:
		type_text = "Event";
		break;
	case LogType::Alert:
		type_text = "Alert";
		break;
	case LogType::Debug:
		type_text = "Debug";
		break;
	case LogType::Error:
		type_text = "Error";
		break;
	case LogType::System:
		type_text = "System";
		break;
	}

	auto zoned_time = std::chrono::zoned_time{ std::chrono::current_zone(), log.time };
	std::string header = std::format("[{}][{:%H:%M:%S}][{}::{}] {}", type_text, zoned_time, log.filename, log.fileline, log.text);

	return header;
}

DOGE_NAMESPACE_END

