#ifndef HEADER_GUARD_PBR_FUNCTIONS
#define HEADER_GUARD_PBR_FUNCTIONS

#include "MaterialData.fxh"
#include "Samplers.fxh"
#include "Textures.fxh"
#include "LightData_Pixel.fxh"




// IBL
uint GetSpecularEnvironmentMapMipLevels()
{
    if (material.use_environment_specular_cubemap)
    {
        uint width, height, levels;
        environment_specular_cubemap.GetDimensions(0, width, height, levels);
        return levels;
    }
    else
    {
        return 0;
    }
}
float3 SampleEnvironmentSpecularMap(float3 view_reflected_vector, float roughness)
{
    uint mip_map_levels = GetSpecularEnvironmentMapMipLevels();
    if (material.use_environment_specular_cubemap)
        return environment_specular_cubemap.SampleLevel(linear_wrap_sampler, view_reflected_vector, roughness * mip_map_levels).rgb;
    else
        return float3(0, 0, 0);
}
float3 SampleIrradianceMap(float3 normal_vector)
{
    if (material.use_irradiance_cubemap)
        return irradiance_cubemap.Sample(linear_wrap_sampler, normal_vector).rgb;
    else
        return float3(0, 0, 0);
}
float2 SampleBRDFLookupTable(float NdotV, float roughness)
{
    if (material.use_brdf_lookup_table)
        return brdf_lookup_table.Sample(linear_clamp_sampler, float2(NdotV, roughness)).xy;
    else
        return float2(0, 0);
}




// PBR (BRDF)
float3 GetHalfVector(float3 view_vector, float3 light_vector)
{
    return normalize(view_vector + light_vector);
}
float3 GetLightReflectVector(float3 light_vector, float3 normal_vector)
{
    return normalize(reflect(light_vector, normal_vector));
}
float3 GetFresnelMinimumReflectanceColor(float non_metallic_reflectance, float3 base_color, float metallic)
{
    return lerp(float3(non_metallic_reflectance, non_metallic_reflectance, non_metallic_reflectance), base_color, metallic);
}
float3 GetFresnelReflectanceColor(float3 F0, float RdotV)
{
    return F0 + (1.0f - F0) * pow(1.0f - RdotV, 5.0f);
}
float GetNormalDistribution(float NdotR, float roughness)
{
    float roughness_square = roughness * roughness;
    float denominator = (NdotR * NdotR) * (roughness_square - 1.0f) + 1.0f;
    return roughness_square / (PI * denominator * denominator);
}
float SchlickGeometricAttenuation(float cos_theta, float k)
{
    return cos_theta / (cos_theta * (1.0f - k) + k);
}
float GetGeometricAttenuation(float NdotL, float NdotV, float roughness)
{
    float r = roughness + 1.0f;
    float k = (r * r) / 8.0f; // 2로 나누면 IBL 용이라는데 뭔 소리임??

    return SchlickGeometricAttenuation(NdotL, k) * SchlickGeometricAttenuation(NdotV, k);
}
float3 LambertianDiffuseLighting(float3 base_color, float3 FR, float metallic)
{
    float3 kD = lerp(float3(1, 1, 1) - FR, float3(0, 0, 0), metallic);
    // 램버트 반사 모델에서 베이스 컬러를 파이로 나누는게 더 현실적인 연산이라는데 Nadarin PBR에서는 생략하고 있다.
    return kD * base_color;
}
float3 CookTorranceSpecular(float3 FR, float ND, float GA, float NdotL, float3 NdotV)
{
    return (FR * ND * GA) / max(EPSILON, 4.0f * NdotL * NdotV); // 0으로 나누기 방지용 EPSILON 방어 코드
}
float3 IBL_LambertianDiffuseLighting(float3 base_color, float3 FR, float metallic, float3 irradiance)
{
    float3 kD = lerp(float3(1, 1, 1) - FR, float3(0, 0, 0), metallic);
    // 여기서도 마찬가지로 파이로 나누는게 더 현실적인 연산이라는데 Nadarian PBR에선 안 써도 된다고 함.
    return kD * base_color * irradiance;
}


float CalculateMappedShadowNormal(float bias, float4 world_pos, int light_idx)
{
    // bias는 shadow acne 보정용
    world_pos.w = 1.0f;
    float4 pos_from_light = mul(world_pos, directional_light[light_idx].view_matrix);
    pos_from_light = mul(pos_from_light, directional_light[light_idx].projection_matrix);
        
    float cur_pixel_depth = pos_from_light.z / pos_from_light.w;
    float2 suv = pos_from_light.xy / pos_from_light.w;
    suv.y = -suv.y; // UV 좌표의 Y축은 반대
    suv = suv * 0.5f + 0.5f; // -1 ~ 1을 0 ~ 1로 변환
    if (suv.x >= 0.0f && suv.x <= 1.0f && suv.y >= 0.0f && suv.y <= 1.0f) // 샘플링 가능한 범위
    {
        float sample_shadow_depth = shadow_map.Sample(linear_wrap_sampler, float3(suv, light_idx)).r;
        if (cur_pixel_depth > sample_shadow_depth + bias)
        {
            return 0.0f;
        }
        else
        {
            return 1.0f;
        }
    }
    else
    {
        return 1.0f;
    }
}
float CalculateMappedShadowPCF(float bias, float4 world_pos, int light_idx)
{
    world_pos.w = 1.0f;
    float4 pos_from_light = mul(world_pos, directional_light[light_idx].view_matrix);
    pos_from_light = mul(pos_from_light, directional_light[light_idx].projection_matrix);
        
    float cur_pixel_depth = pos_from_light.z / pos_from_light.w;
    float2 suv = pos_from_light.xy / pos_from_light.w;
    suv.y = -suv.y; // UV 좌표의 Y축은 반대
    suv = suv * 0.5f + 0.5f; // -1 ~ 1을 0 ~ 1로 변환
    if (suv.x >= 0.0f && suv.x <= 1.0f && suv.y >= 0.0f && suv.y <= 1.0f) // 샘플링 가능한 범위
    {
        float2 offsets[9] =
        {
            float2(-1, -1), float2(0, -1), float2(1, -1),
            float2(-1, 0), float2(0, 0), float2(1, 0),
            float2(-1, 1), float2(0, 1), float2(1, 1)
        };
        float texel_size = 1.0f / SHADOW_MAP_SIZE;
        float shadow_multiplier = 0.0f;
        for (int i = 0; i < 9; ++i)
        {
            float2 sample_uv = suv + offsets[i] * texel_size;
            shadow_multiplier += shadow_map.SampleCmpLevelZero(shadow_map_sampler, float3(sample_uv, light_idx), cur_pixel_depth - bias);
        }
        shadow_multiplier /= 9.0f;
        
        return shadow_multiplier;
    }
    else
    {
        return 1.0f;
    }
}

#endif