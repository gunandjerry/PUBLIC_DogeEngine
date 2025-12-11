#ifndef HEADER_GUARD_MATERIAL_DATA
#define HEADER_GUARD_MATERIAL_DATA

struct Material
{
    bool use_base_color_map;
    bool use_normal_map;
    bool use_opacity_map;
    bool use_emissive_map;
    bool use_ambient_occlusion_map;
    bool use_specular_map;
    bool use_metallic_map;
    bool use_roughness_map;
    bool use_environment_specular_cubemap;
    bool use_irradiance_cubemap;
    bool use_brdf_lookup_table;
    float padding;
    
    float4 albedo;
    float shiness_multiplier;
    float specular_multiplier;
    float metallic_multiplier;
    float roughness_multiplier;
    
};

cbuffer MaterialBuffer : register(b1)
{
    Material material;
}


#endif