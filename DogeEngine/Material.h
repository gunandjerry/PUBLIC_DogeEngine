#pragma once
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "Vertex.h"
#include "Color.h"

DOGE_NAMESPACE_BEGIN

struct Texture;
struct VertexShader;
struct PixelShader;

struct Material
{
	Material();
	~Material();

	// common
	bool use_base_color_map			{ true };
	bool use_normal_map				{ false };
	bool use_opacity_map			{ false };
	bool use_emissive_map			{ false };
	bool use_ambient_occlusion_map	{ false };
	// PhongLighting
	bool use_specular_map			{ false };
	// PBRLighting
	bool use_metallic_map			{ false };
	bool use_roughness_map			{ false };
	// IBL
	bool use_environment_specular_cubemap	{ false }; // IBL Specular Map
	bool use_irradiance_cubemap		{ false }; // IBL Diffuse Irradiance Map
	bool use_brdf_lookup_table		{ false };

	// -------------------------------------------

	// common
	Color albedo{ 1.0f, 1.0f, 1.0f, 1.0f };
	// PhongLighting
	float shiness_multiplier		{ 1.0f };
	float specular_multiplier		{ 1.0f };
	// PBRLighting
	float metallic_multiplier		{ 1.0f };
	float roughness_multiplier		{ 1.0f };

	// -------------------------------------------

private:
	// common
	Texture* base_color_map{ nullptr };
	Texture* normal_map{ nullptr };
	Texture* opacity_map{ nullptr };
	Texture* emissive_map{ nullptr };
	Texture* ambient_occlusion_map{ nullptr };
	// PhongLighting
	Texture* specular_map{ nullptr };
	// PBRLighting
	Texture* metallic_map{ nullptr };
	Texture* roughness_map{ nullptr };
	// IBL
	Texture* environment_specular_cubemap{ nullptr };
	Texture* irradiance_cubemap{ nullptr };
	Texture* brdf_lookup_table{ nullptr };

public:
	void SetBaseColorMap(Texture* texture) { base_color_map = texture; }
	void SetDiffuseMap(Texture* texture) { base_color_map = texture; }
	void SetNormalMap(Texture* texture) { normal_map = texture; }
	void SetOpacityMap(Texture* texture) { opacity_map = texture; }
	void SetEmissiveMap(Texture* texture) { emissive_map = texture; }
	void SetAmbientOcclusionMap(Texture* texture) { ambient_occlusion_map = texture; }
	void SetSpecularMap(Texture* texture) { specular_map = texture; }
	void SetMetallicMap(Texture* texture) { metallic_map = texture; }
	void SetRoughnessMap(Texture* texture) { roughness_map = texture; }
	void SetEnvironmentSpecularCubemap(Texture* texture) { environment_specular_cubemap = texture; }
	void SetIrradianceCubemap(Texture* texture) { irradiance_cubemap = texture; }
	void SetBRDFLookupTable(Texture* texture) { brdf_lookup_table = texture; }

	Texture* GetBaseColorMap() { return base_color_map; }
	Texture* GetDiffuseMap() { return base_color_map; }
	Texture* GetNormalMap() { return normal_map; }
	Texture* GetOpacityMap() { return opacity_map; }
	Texture* GetEmissiveMap() { return emissive_map; }
	Texture* GetAmbientOcclusionMap() { return ambient_occlusion_map; }
	Texture* GetSpecularMap() { return specular_map; }
	Texture* GetMetallicMap() { return metallic_map; }
	Texture* GetRoughnessMap() { return roughness_map; }
	Texture* GetEnvironmentSpecularCubemap() { return environment_specular_cubemap; }
	Texture* GetIrradianceCubemap() { return irradiance_cubemap; }
	Texture* GetBRDFLookupTable() { return brdf_lookup_table; }

private:
	VertexShader* vertex_shader{ nullptr };
	PixelShader* pixel_shader{ nullptr };

public:
	void SetVertexShader(VertexShader* shader) { vertex_shader = shader; }
	void SetPixelShader(PixelShader* shader) { pixel_shader = shader; }

	VertexShader* GetVertexShader() { return vertex_shader; }
	PixelShader* GetPixelShader() { return pixel_shader; }
};

DOGE_NAMESPACE_END

using Material = DogeEngine::Material;