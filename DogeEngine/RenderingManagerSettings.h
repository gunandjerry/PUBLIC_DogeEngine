#pragma once
#include "DogeDefines.h"
#include "DirectXFramework.h"

DOGE_NAMESPACE_BEGIN

struct RenderingManagerSettings
{
	// Initialize
	struct InitializingSettings
	{
		DXGI_FORMAT default_dxgi_texture_format{ DXGI_FORMAT_R8G8B8A8_UNORM };
		D3D_DRIVER_TYPE d3d_driver_type_candidates[3] = { D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP, D3D_DRIVER_TYPE_REFERENCE };
		D3D_FEATURE_LEVEL d3d_feature_level_candidates[3] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1 };
	} initializing;

	// DirectX Specification
	D3D_FEATURE_LEVEL d3d_feature_level{ D3D_FEATURE_LEVEL_11_1 };

	// Environment
	bool use_skybox{ true };
	class Texture* skybox_texture{ nullptr };
	class VertexShader* skybox_vertex_shader{ nullptr };
	class PixelShader* skybox_pixel_shader{ nullptr };
	class SkyboxMesh* skybox_mesh{ nullptr };

	// Window / Texture
	bool window_occluded{ false };

	// Rendering
	bool use_frustum_culling{ true };
	// VSync (모니터 프레임레이트와 프레임 동기화) 사용
	bool use_vsync{ true };
	// VSync를 사용하지 않을 경우 더블 버퍼링 간격
	float flip_buffer_interval{ 0.015f };
	float elapsed_time_from_last_flip{ flip_buffer_interval };
};

DOGE_NAMESPACE_END