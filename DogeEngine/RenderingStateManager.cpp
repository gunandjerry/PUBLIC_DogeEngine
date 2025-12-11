#include "RenderingStateManager.h"
#include "DebugManager.h"
#include "DogeShaderDefines.h"

DOGE_NAMESPACE_BEGIN

RenderingStateManager::RenderingStateManager(ID3D11Device* device, ID3D11DeviceContext* device_context)
{
	CreateSamplerStates(device);
	CreateRasterizerStates(device);
	CreateBlendStates(device);

	RegisterDefaultStatesOnShader(device_context);
	
	SetPrimitiveTopology_TriangleList(device_context);
}

RenderingStateManager::~RenderingStateManager()
{
	SafeRelease(&sampler_linear_wrap);
	SafeRelease(&sampler_linear_clamp);
	SafeRelease(&sampler_linear_border_compare);

	SafeRelease(&rasterizer_solid_cullback_depthclip);

	SafeRelease(&blend_off);
	SafeRelease(&blend_on);

	SafeRelease(&depth_ztest_off);
	SafeRelease(&depth_ztest_on);
}

void RenderingStateManager::CreateSamplerStates(ID3D11Device* device)
{
	HRESULT hr = S_OK;

	D3D11_SAMPLER_DESC sampler_desc{};
	sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER; // 샘플러가 비교를 해야 될 때는 언제?
	sampler_desc.MaxAnisotropy = 1; // 이방성 필터링 비활성화
	sampler_desc.MipLODBias = 0.0f;
	sampler_desc.MinLOD = 0.0f;
	sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
	for (int i = 0; i < 4; ++i) sampler_desc.BorderColor[i] = 0.0f;

	hr = device->CreateSamplerState(&sampler_desc, &sampler_linear_wrap);
	if (FAILED(hr)) Debug::LogError("Failed to create sampler state.");



	sampler_desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampler_desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	sampler_desc.MaxAnisotropy = 1;
	sampler_desc.MipLODBias = 0.0f;
	sampler_desc.MinLOD = 0.0f;
	sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
	for (int i = 0; i < 4; ++i) sampler_desc.BorderColor[i] = 0.0f;

	hr = device->CreateSamplerState(&sampler_desc, &sampler_linear_clamp);
	if (FAILED(hr)) Debug::LogError("Failed to create sampler state.");



	sampler_desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_LINEAR;
	sampler_desc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
	sampler_desc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
	sampler_desc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
	sampler_desc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL; // 샘플러가 비교를 해야 될 때는 언제?
	sampler_desc.MaxAnisotropy = 1;
	sampler_desc.MipLODBias = 0.0f;
	sampler_desc.MinLOD = 0.0f;
	sampler_desc.MaxLOD = D3D11_FLOAT32_MAX;
	for (int i = 0; i < 4; ++i) sampler_desc.BorderColor[i] = 1.0f;

	hr = device->CreateSamplerState(&sampler_desc, &sampler_linear_border_compare);
	if (FAILED(hr)) Debug::LogError("Failed to create sampler state.");
}

void RenderingStateManager::CreateRasterizerStates(ID3D11Device* device)
{
	HRESULT hr = S_OK;

	D3D11_RASTERIZER_DESC rasterizer_desc{};
	rasterizer_desc.FillMode = D3D11_FILL_SOLID;
	rasterizer_desc.CullMode = D3D11_CULL_BACK;
	rasterizer_desc.DepthClipEnable = true;

	hr = device->CreateRasterizerState(&rasterizer_desc, &rasterizer_solid_cullback_depthclip);
	if (FAILED(hr)) Debug::LogError("Failed to create rasterizer state.");
}

void RenderingStateManager::CreateBlendStates(ID3D11Device* device)
{
	HRESULT hr = S_OK;

	D3D11_BLEND_DESC blend_desc{};
	blend_desc.AlphaToCoverageEnable = false;
	blend_desc.IndependentBlendEnable = false;
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		blend_desc.RenderTarget[i].BlendEnable = false; // 블렌딩 비활성화
		blend_desc.RenderTarget[i].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	}
	
	hr = device->CreateBlendState(&blend_desc, &blend_off);
	if (FAILED(hr)) Debug::LogError("Failed to create blend state.");



	blend_desc.AlphaToCoverageEnable = false;
	blend_desc.IndependentBlendEnable = false;
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		blend_desc.RenderTarget[i].BlendEnable = true; // 블렌딩 활성화
		blend_desc.RenderTarget[i].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		blend_desc.RenderTarget[i].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		blend_desc.RenderTarget[i].BlendOp = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[i].BlendOpAlpha = D3D11_BLEND_OP_ADD;
		blend_desc.RenderTarget[i].SrcBlendAlpha = D3D11_BLEND_ONE;
		blend_desc.RenderTarget[i].DestBlendAlpha = D3D11_BLEND_ZERO;
		blend_desc.RenderTarget[i].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	}

	hr = device->CreateBlendState(&blend_desc, &blend_on);
	if (FAILED(hr)) Debug::LogError("Failed to create blend state.");
}

void RenderingStateManager::CreateDepthStencilStates(ID3D11Device* device)
{
	HRESULT hr = S_OK;

	D3D11_DEPTH_STENCIL_DESC desc{};
	desc.StencilReadMask = 0xFF;
	desc.StencilWriteMask = 0xFF;
	desc.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	desc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_INCR;
	desc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	desc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;
	desc.BackFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
	desc.BackFace.StencilDepthFailOp = D3D11_STENCIL_OP_DECR;
	desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;
	desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;

	// z-test on
	{
		desc.DepthFunc = D3D11_COMPARISON_LESS;
		desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
		desc.DepthEnable = true;
		desc.StencilEnable = true;

		hr = device->CreateDepthStencilState(&desc, &depth_ztest_on);
		if (FAILED(hr)) Debug::LogError("Failed to create blend state.");
	}

	// z-test off
	{
		desc.DepthFunc = D3D11_COMPARISON_NEVER;
		desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
		desc.DepthEnable = false;
		desc.StencilEnable = false;

		hr = device->CreateDepthStencilState(&desc, &depth_ztest_on);
		if (FAILED(hr)) Debug::LogError("Failed to create blend state.");
	}
}

void RenderingStateManager::RegisterDefaultStatesOnShader(ID3D11DeviceContext* device_context)
{
	device_context->PSSetSamplers(0, 1, &sampler_linear_wrap);
	device_context->PSSetSamplers(1, 1, &sampler_linear_clamp);
	device_context->PSSetSamplers(2, 1, &sampler_linear_border_compare);

	device_context->RSSetState(rasterizer_solid_cullback_depthclip);

	device_context->OMSetDepthStencilState(depth_ztest_on, 1);

	device_context->OMSetBlendState(blend_off, nullptr, 0xFFFFFFFF);
}

void RenderingStateManager::TurnOnAlphaBlend(ID3D11DeviceContext* device_context)
{
	device_context->OMSetBlendState(blend_on, nullptr, 0xFFFFFFFF);
}

void RenderingStateManager::TurnOffAlphaBlend(ID3D11DeviceContext* device_context)
{
	device_context->OMSetBlendState(blend_off, nullptr, 0xFFFFFFFF);
}

void RenderingStateManager::TurnOnDepthTest(ID3D11DeviceContext* device_context)
{
}

void RenderingStateManager::TurnOffDepthTest(ID3D11DeviceContext* device_context)
{
}

void RenderingStateManager::SetPrimitiveTopology_TriangleList(ID3D11DeviceContext* device_context)
{
	device_context->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}

void RenderingStateManager::SetPrimitiveTopology_LineList(ID3D11DeviceContext* device_context)
{
	device_context->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_LINELIST);
}

DOGE_NAMESPACE_END

