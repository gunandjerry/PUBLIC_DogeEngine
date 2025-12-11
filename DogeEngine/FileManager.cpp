#include "FileManager.h"
#include "DebugManager.h"
#include "Object.h"

DOGE_NAMESPACE_BEGIN

void FileManager::WriteObjectBinaryFile(Object* object, std::string path)
{
	std::ofstream fileWrite(path.c_str(), std::ios::binary);
	if (!fileWrite)
	{
		Debug::LogError("failed to open file for writing.");
		return;
	}

	fileWrite.write(reinterpret_cast<char*>(object), sizeof(*object));
}

void FileManager::ReadObjectBinaryFile(std::string path)
{
	std::ifstream fileRead(path.c_str(), std::ios::binary);
	if (!fileRead)
	{
		Debug::LogError("failed to open file for reading.");
		return;
	}

	//fileRead.read();
}

DOGE_NAMESPACE_END