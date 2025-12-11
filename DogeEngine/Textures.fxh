#ifndef HEADER_GUARD_TEXTURES
#define HEADER_GUARD_TEXTURES

#include "ShaderDefines.fxh"

Texture2D base_color_map : register(t0);
Texture2D normal_map : register(t1);
Texture2D opacity_map : register(t2);
Texture2D emissive_map : register(t3);
Texture2D ambient_occlusion_map : register(t4);
Texture2D specular_map : register(t5);
Texture2D metallic_map : register(t6);
Texture2D roughness_map : register(t7);
TextureCube environment_specular_cubemap : register(t8);
TextureCube irradiance_cubemap : register(t9);
Texture2D brdf_lookup_table : register(t10);
Texture2DArray shadow_map : register(t11);
Texture2D depth_map : register(t12);
TextureCube skybox : register(t13);
Texture2DArray gbuffer : register(t14);

Texture2D billboard : register(t20);
Texture2D particle : register(t21);

#endif

