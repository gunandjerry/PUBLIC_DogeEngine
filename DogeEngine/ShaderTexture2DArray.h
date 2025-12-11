#pragma once
#include <vector>
#include "DogeDefines.h"
#include "DirectXFramework.h"

// Memo
// 1. Texture2DArray¿« ∫‰∏¶ ª˝º∫«“ ∂ß µ∏‡º«¿∫ π›µÂΩ√ Texture2DArray ≈∏¿‘¿ª Ω·æﬂ «—¥Ÿ.

DOGE_NAMESPACE_BEGIN

class ShaderTexture2DArray
{
	uint array_size{ 0 };
	ID3D11Texture2D* texture{ nullptr };

	// ≥π ¿Â¿∏∑Œ ¿⁄∏• ∫‰ (∑ª¥ı ≈∏∞Ÿ¿Ã≥™ µ™Ω∫ Ω∫≈ŸΩ« ∫‰∑Œ æµ ∂ß)
	std::vector<ID3D11ShaderResourceView*> sliced_srvs;
	std::vector<ID3D11DepthStencilView*> sliced_dsvs;
	std::vector<ID3D11RenderTargetView*> slicecd_rtvs;

	// π∂≈ ¿Ã ∫‰ (¿Ã∞… µÓ∑œ«œ∏È HLSLø°º≠ ¿Œµ¶ΩÃ«ÿº≠ √£æ∆æﬂ «‘)
	ID3D11ShaderResourceView* bundle_srv{ nullptr };
	ID3D11DepthStencilView* bundle_dsv{ nullptr };
	ID3D11RenderTargetView* bundle_rtv{ nullptr };


public:
	ShaderTexture2DArray() = delete;
	ShaderTexture2DArray(const ShaderTexture2DArray&) = delete;
	ShaderTexture2DArray(ID3D11Device* device, UINT width, UINT height, UINT array_size, DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlag);
	ShaderTexture2DArray(ID3D11Texture2D* texture, uint array_size);
	~ShaderTexture2DArray();

	void MakeShaderResourceView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level);
	void MakeDepthStencilView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT mip_slice);
	void MakeRenderTargetView(ID3D11Device* device, int index, DXGI_FORMAT format, UINT mip_slice);

	void MakeShaderResourceViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT most_detailed_mip, UINT mip_level);
	void MakeDepthStencilViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice);
	void MakeRenderTargetViewBundle(ID3D11Device* device, DXGI_FORMAT format, UINT mip_slice);

	ID3D11Texture2D* GetTexture2DArray() { return texture; }
	ID3D11ShaderResourceView* GetShaderResourceViewBundle() { return bundle_srv; }
	ID3D11DepthStencilView* GetDepthStencilViewBundle() { return bundle_dsv; }
	ID3D11RenderTargetView* GetRenderTargetViewBundle() { return bundle_rtv; }

	ID3D11Texture2D** GetTexture2DArrayAddress() { return &texture; }
	ID3D11ShaderResourceView** GetShaderResourceViewBundleAddress() { return &bundle_srv; }
	ID3D11DepthStencilView** GetDepthStencilViewBundleAddress() { return &bundle_dsv; }
	ID3D11RenderTargetView** GetRenderTargetViewBundleAddress() { return &bundle_rtv; }


	ID3D11ShaderResourceView* GetShaderResourceView(int index) { return sliced_srvs[index]; }
	ID3D11DepthStencilView* GetDepthStencilView(int index) { return sliced_dsvs[index]; }
	ID3D11RenderTargetView* GetRenderTargetView(int index) { return slicecd_rtvs[index]; }

	ID3D11ShaderResourceView** GetShaderResourceViewAddress(int index) { return &sliced_srvs[index]; }
	ID3D11DepthStencilView** GetDepthStencilViewAddress(int index) { return &sliced_dsvs[index]; }
	ID3D11RenderTargetView** GetRenderTargetViewAddress(int index) { return &slicecd_rtvs[index]; }
};

DOGE_NAMESPACE_END
