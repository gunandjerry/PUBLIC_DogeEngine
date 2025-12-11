#pragma once
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "Color.h"

DOGE_NAMESPACE_BEGIN

struct MaterialDataContainer
{
	// HLSL은 bool 타입에도 4바이트를 사용한다.
	int use_base_color_map;
	int use_normal_map;
	int use_opacity_map;
	int use_emissive_map;
	int use_ambient_occlusion_map;
	int use_specular_map;
	int use_metallic_map;
	int use_roughness_map;
	int use_environment_specular_cubemap;
	int use_irradiance_cubemap;
	int use_brdf_lookup_table;
	float padding; // 16바이트 정렬 철저

	Color albedo;
	float shiness_multiplier;
	float specular_multiplier;
	float metallic_multiplier;
	float roughness_multiplier;
};

DOGE_NAMESPACE_END