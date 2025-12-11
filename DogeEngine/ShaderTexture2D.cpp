#include "ShaderTexture2D.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

ShaderTexture2D::ShaderTexture2D(ID3D11Device* device, UINT width, UINT height, DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlag)
{
	D3D11_TEXTURE2D_DESC tDesc = {};
	tDesc.Width = width;
	tDesc.Height = height;
	tDesc.MipLevels = 1;
	tDesc.ArraySize = 1;
	tDesc.Format = format;
	tDesc.SampleDesc.Count = 1;
	tDesc.SampleDesc.Quality = 0;
	tDesc.Usage = usage;
	tDesc.BindFlags = bindFlag;
	tDesc.CPUAccessFlags = 0;
	tDesc.MiscFlags = 0;

	HRESULT hr = device->CreateTexture2D(&tDesc, NULL, &texture);
	if (FAILED(hr)) Debug::LogError("Failed to create shader texture 2d.");
}

ShaderTexture2D::ShaderTexture2D(ID3D11Texture2D* texture)
{
	this->texture = texture;
}

ShaderTexture2D::~ShaderTexture2D()
{
	SafeRelease(&rtv);
	SafeRelease(&dsv);
	SafeRelease(&srv);
	SafeRelease(&texture);
}

void ShaderTexture2D::MakeShaderResourceView(ID3D11Device* device, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level)
{
	if (srv != nullptr)
	{
		Debug::LogError("Shader resource view of shader texture 2d already exists.");
		return;
	}

	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MostDetailedMip = most_detailed_mip;
	srvDesc.Texture2D.MipLevels = mip_level;

	HRESULT hr = device->CreateShaderResourceView(texture, &srvDesc, &srv);
	if (FAILED(hr)) Debug::LogError("Failed to create shader resource view.");
}

void ShaderTexture2D::MakeDepthStencilView(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice)
{
	if (dsv != nullptr)
	{
		Debug::LogError("Depth stencil view of shader texture 2d already exists.");
		return;
	}

	D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
	descDSV.Format = format;
	descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	descDSV.Texture2D.MipSlice = mip_slice;

	HRESULT hr = device->CreateDepthStencilView(texture, &descDSV, &dsv);
	if (FAILED(hr)) Debug::LogError("Failed to create depth stencil view.");
}

void ShaderTexture2D::MakeRenderTargetView(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice)
{
	if (rtv != nullptr)
	{
		Debug::LogError("Render target view of shader texture 2d already exists.");
		return;
	}

	D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
	rtvDesc.Format = format;
	rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	rtvDesc.Texture2D.MipSlice = mip_slice;

	HRESULT hr = device->CreateRenderTargetView(texture, &rtvDesc, &rtv);
	if (FAILED(hr)) Debug::LogError("Failed to create render target view.");
}

DOGE_NAMESPACE_END
