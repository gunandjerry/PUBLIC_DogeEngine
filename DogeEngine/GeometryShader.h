#pragma once
#include <string>
#include <filesystem>
#include "DirectXFramework.h"
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

struct GeometryShader
{
private:
	ID3D11GeometryShader* shader;
public:
	GeometryShader(std::wstring_view path);
	~GeometryShader();

	ID3D11GeometryShader* GetShader() { return shader; }
};

DOGE_NAMESPACE_END

using GeometryShader = DogeEngine::GeometryShader;