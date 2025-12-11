#pragma once
#include <fstream>
#include <filesystem>
#include "DogeDefines.h"
#include "ILogWriter.h"

DOGE_NAMESPACE_BEGIN

class FileWriter : public ILogWriter
{
	std::string target_path;
public:
	FileWriter(std::string_view target_path) : target_path(target_path) {}

public:
	virtual void Write(std::string_view text) override
	{
		std::ofstream file(target_path, std::ios::app);
		if (file.is_open())
		{
			file << text << "\n";
			file.close();
		}
		else
		{
			throw std::exception("Failed to open file.");
		}
	}
};

DOGE_NAMESPACE_END