#include "ShaderDefines.fxh"
#include "SampleTexture.fxh"
#include "PBRFunctions.fxh"




struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float4 world_pos : POSITION;
    float3 normal : NORMAL;
    float3 tangent : TANGENT;
    float3 binormal : BINORMAL;
    float2 uv : TEXCOORD0;
    
    // 카메라로 향하는 벡터를 구하려면 월드 좌표가 필요하므로, VS에서 구해서 전달한다.
    float3 to_camera : TEXCOORD1; // 임의의 데이터는 TEXCOORD 시맨틱을 사용하는 것이 일반적
    
    // R, L 벡터는 PS에 전달된 라이트 정보가 필요하므로 PS에서 계산한다.
};


float4 PBRLighting(float3 raw_normal_vector, float3 tangent, float3 binormal, float3 raw_view_vector, float2 uv, float4 world_pos)
{
    float3 base_color = SampleBaseColorMap(uv, true);
    float3 normal_vector = GetNormalVector(raw_normal_vector, tangent, binormal, uv);
    float3 view_vector = normalize(raw_view_vector);

    float metallic = GetMetallic(uv);
    float roughness = GetRoughness(uv);
    
    float NdotV = max(0.0f, dot(normal_vector, view_vector)); // = 법선벡터와 뷰벡터 사이의 각도
    float3 view_reflected = reflect(-view_vector, normal_vector);
    
    // 프레넬 반사 최저 반사컬러
    float3 F0 = GetFresnelMinimumReflectanceColor(0.04f, base_color, metallic);
    
    
    // Directly reflected color - BRDF
    float3 direct_light_color = 0.0f;
    [unroll]
    for (int i = 0; i < directional_light_num; ++i)
    {
        //float shadow_multiplier = CalculateMappedShadowNormal(0.001f, world_pos, i);
        float shadow_multiplier = CalculateMappedShadowPCF(0.001f, world_pos, i);
        //shadow_multiplier = CalculateMappedShadowNormal(0.00001f, world_pos, i);
        
        
        float3 light_vector = -normalize(directional_light[i].direction);
        float light_intensity = directional_light[i].diffuse_intensity;
        float3 light_color = directional_light[i].diffuse_color;
        
        //float3 light_reflected = GetLightReflectVector(normalize(directional_light[i].direction), normal_vector); // 비싸
        float3 light_reflected = GetHalfVector(view_vector, light_vector); // 저렴해
        
        float NdotL = max(0.0f, dot(normal_vector, light_vector));
        float NdotR = max(0.0f, dot(normal_vector, light_reflected));
        float RdotV = max(0.0f, dot(light_reflected, view_vector));
        
        // 프레넬 반사 ~ 프레넬 현상에 의한 반사
        float3 FR = GetFresnelReflectanceColor(F0, RdotV);
        // 법선 분포 함수 ~ 거칠기, 입사각, 시야각을 고려한 반사율 계산 함수
        // roughness가 너무 작으면 specular highlight가 없어져 버려서 0.1 정도를 최소값으로 사용
        float ND = GetNormalDistribution(NdotR, max(0.1f, roughness));
        // 기하학적 감쇠 모델 ~ 거친 면일 수록 반사되는 미세면이 줄어드는 원리
        float GA = GetGeometricAttenuation(NdotL, NdotV, roughness);
        
        // lambertian diffuse model
        float3 diffuse_brdf = LambertianDiffuseLighting(base_color, FR, metallic);
        float3 specular_brdf = CookTorranceSpecular(FR, ND, GA, NdotL, NdotV);

        direct_light_color += (diffuse_brdf + specular_brdf) * light_color * light_intensity * NdotL * shadow_multiplier;
    }
    
    // Ambient light color - IBL
    float3 ambient_light_color;
    {
        // 방사조도
        float3 irradiance = SampleIrradianceMap(normal_vector);
        // 간접광에 대한 프레넬 반사
        float3 FR = GetFresnelReflectanceColor(F0, NdotV);
        
        float3 diffuse_ibl = IBL_LambertianDiffuseLighting(base_color, FR, metallic, irradiance);
        
        float3 specular_irradiance = SampleEnvironmentSpecularMap(view_reflected, roughness);
        float2 brdf_lookup_table = SampleBRDFLookupTable(NdotV, roughness);

        float3 specular_ibl = (F0 * brdf_lookup_table.x + brdf_lookup_table.y) * specular_irradiance;
        
        ambient_light_color = diffuse_ibl + specular_ibl;
    }
    
    float3 final_color = direct_light_color + ambient_light_color;
    final_color *= (float3) material.albedo;
    // gamma decode
    final_color = pow(final_color, DIVIDE_GAMMA);
    
    
    
    float alpha = GetOpacityAlpha(uv);
    if (alpha < 0.001f)
        discard;
    
    return float4(final_color, alpha);
}






float4 main(PS_INPUT input) : SV_TARGET
{
    //return shadow_map[0].Sample(linear_clamp_sampler, input.uv);
    
    
    
    //return GetPhongLightingColor(input.uv, input.normal, input.tangent, input.binormal, input.to_camera);
    return PBRLighting(input.normal, input.tangent, input.binormal, input.to_camera, input.uv, input.world_pos);
    
    //float3 view_vector = normalize(input.to_camera);
    //float3 light_vector = -normalize(directional_light[0].direction);
    //float3 normal_vector = GetNormalVector(input.normal, input.tangent, input.binormal, input.uv);
    //float3 reflected_color = PBRLighting(input.normal, input.tangent, input.binormal, input.to_camera, input.uv);


    //float4 final_color = float4(reflected_color, 1);
    //if (material.use_opacity_map == true)
    //{
    //    final_color.a = opacity_map.Sample(linear_wrap_sampler, input.uv).a;
    //    final_color.a *= material.albedo.a;
    //}
    //else
    //{
    //    final_color.a = material.albedo.a;
    //}

    //if (final_color.a < 0.001f)
    //    discard;

    //return final_color;
}

    ////Pixelization Sample
    //float2 pixelationSize = float2(10.0f, 10.0f);
    //float2 resolution = float2(1920, 1080);
    //float2 gridSize = pixelationSize / resolution;
    //// 텍스처 좌표를 그리드 단위로 양자화
    //float2 quantizedUV = floor(input.uv / gridSize) * gridSize;
    //// 양자화된 텍스처 좌표에서 샘플링
    //float4 color = diffuse_map.Sample(normal_sampler, quantizedUV);
    //return color;
    
    //// Toon shading sample
    //final_color = ceil(final_color * 3.0f) / 3.0f;
    
    //// rim light sample
    //float3 to_camera_normalized = normalize(input.to_camera);
    //float NdotL = dot(bumpNormal, to_camera_normalized);
    //final_color += float4(0, 0, 1, 1) * (1 - NdotL);
    //final_color.a = 1.0f;
    
    // toon ramp sample
    //float3 to_camera_normalized = normalize(input.to_camera);
    //float NdotL = dot(bumpNormal, to_camera_normalized);
    //if (NdotL < 0.0f) NdotL = 0.0f;
    //float x = (NdotL);
    //float y = reflect_color.r;
    //float4 toon_ramp_color = diffuse_map.Sample(normal_sampler, float2(x, y));
    //return toon_ramp_color;