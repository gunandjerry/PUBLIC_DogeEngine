#include "ShaderTexture2DArray.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

ShaderTexture2DArray::ShaderTexture2DArray(ID3D11Device* device, UINT width, UINT height, UINT array_size, DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlag)
{
	D3D11_TEXTURE2D_DESC tDesc = {};
	tDesc.Width = width;
	tDesc.Height = height;
	tDesc.MipLevels = 1;
	tDesc.ArraySize = array_size;
	tDesc.Format = format;
	tDesc.SampleDesc.Count = 1;
	tDesc.SampleDesc.Quality = 0;
	tDesc.Usage = usage;
	tDesc.BindFlags = bindFlag;
	tDesc.CPUAccessFlags = 0;
	tDesc.MiscFlags = 0;

	HRESULT hr = device->CreateTexture2D(&tDesc, NULL, &texture);
	if (FAILED(hr)) Debug::LogError("Failed to create shader texture 2d.");

	this->array_size = array_size;

	sliced_srvs.resize(array_size, nullptr);
	sliced_dsvs.resize(array_size, nullptr);
	slicecd_rtvs.resize(array_size, nullptr);
}

ShaderTexture2DArray::ShaderTexture2DArray(ID3D11Texture2D* texture, uint array_size)
{
	this->texture = texture;
	this->array_size = array_size;

	sliced_srvs.resize(array_size, nullptr);
	sliced_dsvs.resize(array_size, nullptr);
	slicecd_rtvs.resize(array_size, nullptr);
}

ShaderTexture2DArray::~ShaderTexture2DArray()
{
	for (auto* view : sliced_srvs)
	{
		SafeRelease(&view);
	}
	for (auto* view : sliced_dsvs)
	{
		SafeRelease(&view);
	}
	for (auto* view : slicecd_rtvs)
	{
		SafeRelease(&view);
	}

	SafeRelease(&bundle_srv);
	SafeRelease(&bundle_dsv);
	SafeRelease(&bundle_rtv);

	SafeRelease(&texture);
}

void ShaderTexture2DArray::MakeShaderResourceView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level)
{
	if (sliced_srvs[index] != nullptr)
	{
		Debug::LogError("Shader resource view of shader texture 2d already exists.");
		return;
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = index;
	desc.Texture2DArray.ArraySize = 1;
	desc.Texture2DArray.MostDetailedMip = most_detailed_mip;
	desc.Texture2DArray.MipLevels = mip_level;

	HRESULT hr = device->CreateShaderResourceView(texture, &desc, &sliced_srvs[index]);
	if (FAILED(hr))
	{
		Debug::LogError("Failed to create shader resource view.");
	}
}

void ShaderTexture2DArray::MakeDepthStencilView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT mip_slice)
{
	if (sliced_dsvs[index] != nullptr)
	{
		Debug::LogError("Depth stencil view of shader texture 2d already exists.");
		return;
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = index;
	desc.Texture2DArray.ArraySize = 1;
	desc.Texture2DArray.MipSlice = mip_slice;

	HRESULT hr = device->CreateDepthStencilView(texture, &desc, &sliced_dsvs[index]);
	if (FAILED(hr)) Debug::LogError("Failed to create depth stencil view.");
}

void ShaderTexture2DArray::MakeRenderTargetView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT mip_slice)
{
	if (slicecd_rtvs[index] != nullptr)
	{
		Debug::LogError("Render target view of shader texture 2d already exists.");
		return;
	}

	D3D11_RENDER_TARGET_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = index;
	desc.Texture2DArray.ArraySize = 1;
	desc.Texture2DArray.MipSlice = mip_slice;

	HRESULT hr = device->CreateRenderTargetView(texture, &desc, &slicecd_rtvs[index]);
	if (FAILED(hr)) Debug::LogError("Failed to create render target view.");
}

void ShaderTexture2DArray::MakeShaderResourceViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level)
{
	if (bundle_srv != nullptr)
	{
		Debug::LogError("Shader resource view of shader texture 2d already exists.");
		return;
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = 0;
	desc.Texture2DArray.ArraySize = array_size;
	desc.Texture2DArray.MostDetailedMip = most_detailed_mip;
	desc.Texture2DArray.MipLevels = mip_level;

	HRESULT hr = device->CreateShaderResourceView(texture, &desc, &bundle_srv);
	if (FAILED(hr)) Debug::LogError("Failed to create shader resource view.");
}

void ShaderTexture2DArray::MakeDepthStencilViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice)
{
	if (bundle_dsv != nullptr)
	{
		Debug::LogError("Depth stencil view of shader texture 2d already exists.");
		return;
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = 0;
	desc.Texture2DArray.ArraySize = array_size;
	desc.Texture2DArray.MipSlice = mip_slice;

	HRESULT hr = device->CreateDepthStencilView(texture, &desc, &bundle_dsv);
	if (FAILED(hr)) Debug::LogError("Failed to create depth stencil view.");
}

void ShaderTexture2DArray::MakeRenderTargetViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice)
{
	if (bundle_rtv != nullptr)
	{
		Debug::LogError("Render target view of shader texture 2d already exists.");
		return;
	}

	D3D11_RENDER_TARGET_VIEW_DESC desc = {};
	desc.Format = format;
	desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
	desc.Texture2DArray.FirstArraySlice = 0;
	desc.Texture2DArray.ArraySize = array_size;
	desc.Texture2DArray.MipSlice = mip_slice;

	HRESULT hr = device->CreateRenderTargetView(texture, &desc, &bundle_rtv);
	if (FAILED(hr)) Debug::LogError("Failed to create render target view.");
}

DOGE_NAMESPACE_END
