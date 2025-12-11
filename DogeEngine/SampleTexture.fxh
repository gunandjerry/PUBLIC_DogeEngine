#ifndef HEADER_GUARD_SAMPLE_TEXTURE
#define HEADER_GUARD_SAMPLE_TEXTURE

#include "ShaderDefines.fxh"
#include "Textures.fxh"
#include "Samplers.fxh"
#include "MaterialData.fxh"

float4 SampleBaseColorMap(float2 uv, bool gamma_correction)
{
    if (material.use_base_color_map)
    {
        if (gamma_correction)
        {
            float4 base_color = base_color_map.Sample(linear_clamp_sampler, uv);
            return pow(base_color, GAMMA);

        }
        else
        {
            return base_color_map.Sample(linear_clamp_sampler, uv);
        }
    }
    else
    {
        return float4(1, 1, 1, 1);
    }
}

float3 GetNormalVector(float3 normal_raw, float3 tangent, float3 binormal, float2 uv)
{
    normal_raw = normalize(normal_raw);
    
    if (material.use_normal_map == false)
        return normal_raw;
    
    tangent = normalize(tangent);
    binormal = normalize(binormal);

    float4 bump = normal_map.Sample(linear_clamp_sampler, uv);
    bump = (bump * 2.0f) - 1.0f; // 범위 확장 (0~1 to -1~1)
    float3 bumpNormal = normal_raw + bump.x * tangent + bump.y * binormal;
    bumpNormal = normalize(bumpNormal);

    return bumpNormal;
}

float GetOpacityAlpha(float2 uv)
{
    if (material.use_opacity_map)
    {
        // 텍스쳐 포맷에 따라 r 위치에 데이터가 없을 수도 있음
        // 대표적으로 8비트 포맷 tga 파일 알파맵에는 a 자리에 있다.
        float alpha_candidate = opacity_map.Sample(linear_clamp_sampler, uv).a;
        
        if (alpha_candidate > EPSILON)
        {
            return material.albedo.a * alpha_candidate;
        }
        else
        {
            return material.albedo.a * opacity_map.Sample(linear_clamp_sampler, uv).r;
        }
    }
    else
    {
        return material.albedo.a;
    }
}

float4 SampleEmissiveMap(float2 uv)
{
    if (material.use_emissive_map)
        return emissive_map.Sample(linear_clamp_sampler, uv);
    else
        return float4(0, 0, 0, 0);
}
float SampleAmbientOcclusionMap(float2 uv)
{
    if (material.use_ambient_occlusion_map)
        return ambient_occlusion_map.Sample(linear_clamp_sampler, uv).r;
    else
        return 1.0f;
}

float GetMetallic(float2 uv)
{
    if (material.use_metallic_map)
    {
        return material.metallic_multiplier * metallic_map.Sample(linear_clamp_sampler, uv).r;
    }
    else
    {
        return material.metallic_multiplier;
    }
}

float GetRoughness(float2 uv)
{
    if (material.use_roughness_map)
    {
        return material.roughness_multiplier * roughness_map.Sample(linear_clamp_sampler, uv).r;
    }
    else
    {
        return material.roughness_multiplier;
    }
}



#endif