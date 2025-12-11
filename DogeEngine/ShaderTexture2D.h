#pragma once
#include "DogeDefines.h"
#include "DirectXFramework.h"

DOGE_NAMESPACE_BEGIN

class ShaderTexture2D
{
	ID3D11Texture2D* texture{ nullptr };
	ID3D11ShaderResourceView* srv{ nullptr };
	ID3D11DepthStencilView* dsv{ nullptr };
	ID3D11RenderTargetView* rtv{ nullptr };
public:
	ShaderTexture2D() = delete;
	ShaderTexture2D(const ShaderTexture2D&) = delete;
	ShaderTexture2D(ID3D11Device* device, UINT width, UINT height, DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlag);
	ShaderTexture2D(ID3D11Texture2D* texture);
	~ShaderTexture2D();

	void MakeShaderResourceView(ID3D11Device* device, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level);
	void MakeDepthStencilView(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice);
	void MakeRenderTargetView(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice);

	ID3D11Texture2D* GetTexture2D() { return texture; }
	ID3D11ShaderResourceView* GetShaderResourceView() { return srv; }
	ID3D11DepthStencilView* GetDepthStencilView() { return dsv; }
	ID3D11RenderTargetView* GetRenderTargetView() { return rtv; }

	ID3D11Texture2D** GetTexture2DAddress() { return &texture; }
	ID3D11ShaderResourceView** GetShaderResourceViewAddress() { return &srv; }
	ID3D11DepthStencilView** GetDepthStencilViewAddress() { return &dsv; }
	ID3D11RenderTargetView** GetRenderTargetViewAddress() { return &rtv; }
};

DOGE_NAMESPACE_END
