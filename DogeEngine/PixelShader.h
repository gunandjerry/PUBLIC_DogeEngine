#pragma once
#include <vector>
#include <string>
#include <filesystem>
#include "DirectXFramework.h"
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

struct PixelShader {
private:
	ID3D11PixelShader* shader;
public:
	PixelShader(std::wstring_view path);
	~PixelShader();

	ID3D11PixelShader* GetShader() { return shader; }
};

DOGE_NAMESPACE_END

using PixelShader = DogeEngine::PixelShader;