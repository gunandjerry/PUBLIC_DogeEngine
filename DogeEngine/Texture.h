#pragma once
#include <string>
#include "DirectXFramework.h"
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class Texture
{
	ID3D11ShaderResourceView* texture{ nullptr };

	ScratchImage LoadTextureFromFile(std::wstring_view path);
public:
	Texture(ID3D11Device* device, std::wstring_view path);
	~Texture();


	ID3D11ShaderResourceView* GetShaderResourceView() { return texture; }
	ID3D11ShaderResourceView** GetShaderResourceViewAddress() { return &texture; }
};

DOGE_NAMESPACE_END

using Texture = DogeEngine::Texture;