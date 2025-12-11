#pragma once
#include "DogeDefines.h"
#include "DirectXFramework.h"

DOGE_NAMESPACE_BEGIN

class RenderingStateManager
{
	static constexpr uint SAMPLER_SLOT_LINEAR_WRAP{ 0 };
	static constexpr uint SAMPLER_SLOT_LINEAR_CLAMP{ 1 };
	static constexpr uint SAMPLER_SLOT_LINEAR_BORDER_COMPARE{ 2 }; // SamplerComparisonState

	ID3D11SamplerState* sampler_linear_wrap{ nullptr }; // uv를 벗어나면 반대편으로
	ID3D11SamplerState* sampler_linear_clamp{ nullptr }; // uv를 벗어나면 경계값으로
	ID3D11SamplerState* sampler_linear_border_compare{ nullptr }; // uv를 벗어나면 정해진 값으로 / 쉐도우 맵 베이킹용

	ID3D11RasterizerState* rasterizer_solid_cullback_depthclip{ nullptr };

	ID3D11BlendState* blend_off{ nullptr }; // 디퍼드 렌더링, G-Buffer 생성용
	ID3D11BlendState* blend_on{ nullptr }; // 포워드 렌더링용

	ID3D11DepthStencilState* depth_ztest_off{ nullptr }; // 스카이박스 드로잉용
	ID3D11DepthStencilState* depth_ztest_on{ nullptr };

private:
	void CreateSamplerStates(ID3D11Device* device);
	void CreateRasterizerStates(ID3D11Device* device);
	void CreateBlendStates(ID3D11Device* device);
	void CreateDepthStencilStates(ID3D11Device* device);

	void RegisterDefaultStatesOnShader(ID3D11DeviceContext* device_context);
public:
	RenderingStateManager(ID3D11Device* device, ID3D11DeviceContext* device_context);
	~RenderingStateManager();

	void TurnOnAlphaBlend(ID3D11DeviceContext* device_context);
	void TurnOffAlphaBlend(ID3D11DeviceContext* device_context);

	void TurnOnDepthTest(ID3D11DeviceContext* device_context);
	void TurnOffDepthTest(ID3D11DeviceContext* device_context);

	void SetPrimitiveTopology_TriangleList(ID3D11DeviceContext* device_context);
	void SetPrimitiveTopology_LineList(ID3D11DeviceContext* device_context);
};

DOGE_NAMESPACE_END