#pragma once
#include <fstream>
#include <string>
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class Object;

class FileManager
{
public:
	static void WriteObjectBinaryFile(Object* object, std::string path);
	static void ReadObjectBinaryFile(std::string path);
};

DOGE_NAMESPACE_END

using FileManager = DogeEngine::FileManager;