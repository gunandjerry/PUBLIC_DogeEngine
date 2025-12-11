#include "Texture.h"
#include "Core.h"
#include "DebugManager.h"
#include "RenderingManager.h"

DOGE_NAMESPACE_BEGIN

Texture::Texture(ID3D11Device* device, std::wstring_view path)
{
	ScratchImage image = LoadTextureFromFile(path);
	HRESULT hr = CreateShaderResourceView(device, image.GetImages(), image.GetImageCount(), image.GetMetadata(), &texture);
	if (FAILED(hr))
	{
		Debug::LogError("Failed to create shader resource view.");
		return;
	}
}


Texture::~Texture()
{
	SafeRelease(&texture);
}

ScratchImage Texture::LoadTextureFromFile(std::wstring_view path)
{
	HRESULT hr;
	ScratchImage image;
	WCHAR ext[_MAX_EXT];
	_wsplitpath_s(path.data(), nullptr, 0, nullptr, 0, nullptr, 0, ext, _MAX_EXT);

	if (_wcsicmp(ext, L".dds") == 0)
	{
		hr = LoadFromDDSFile(path.data(), DDS_FLAGS_NONE, nullptr, image);
	}
	else if (_wcsicmp(ext, L".tga") == 0)
	{
		hr = LoadFromTGAFile(path.data(), nullptr, image);
	}
	else
	{
		hr = LoadFromWICFile(path.data(), WIC_FLAGS_NONE, nullptr, image);
	}

	if (FAILED(hr))
	{
		Debug::LogError("Failed to load texture from image.");
	}

	return image;
}

DOGE_NAMESPACE_END