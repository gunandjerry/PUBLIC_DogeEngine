#include "ShaderDefines.fxh"
#include "Textures.fxh"
#include "Samplers.fxh"
#include "PBRFunctions.fxh"
#include "TransformData_Pixel.fxh"


// 아직 디퍼드 라이팅 연산은 안 했음.
float3 PBRLighting(float3 normal_vector, float3 view_vector, float3 albedo, float3 base_color, float4 world_pos, float metallic, float roughness, float3 env_specular, float3 irradiance, float2 brdf_lookup)
{
    float NdotV = max(0.0f, dot(normal_vector, view_vector)); // = 법선벡터와 뷰벡터 사이의 각도
    float3 view_reflected = reflect(-view_vector, normal_vector);
    
    // 프레넬 반사 최저 반사컬러
    float3 F0 = GetFresnelMinimumReflectanceColor(0.04f, base_color, metallic);
    
    // Directly reflected color - BRDF
    float3 direct_light_color = 0.0f;
    [unroll]
    for (int i = 0; i < directional_light_num; ++i)
    {
        //float shadow_multiplier = CalculateMappedShadowNormal(0.001f, world_pos, i); // 각짐
        float shadow_multiplier = CalculateMappedShadowPCF(0.001f, world_pos, i); // 보드러움
        
        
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
        // 간접광에 대한 프레넬 반사
        float3 FR = GetFresnelReflectanceColor(F0, NdotV);
        
        float3 diffuse_ibl = IBL_LambertianDiffuseLighting(base_color, FR, metallic, irradiance);
        
        float3 specular_ibl = (F0 * brdf_lookup.x + brdf_lookup.y) * env_specular;
        
        ambient_light_color = diffuse_ibl + specular_ibl;
    }
    
    float3 final_color = direct_light_color + ambient_light_color;
    final_color *= albedo;
    
    // gamma decode
    final_color = pow(final_color, DIVIDE_GAMMA);
    
    return final_color;
}







struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    float3 world_pos = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 0));
    float3 view_vector = normalize(transform.camera_position - world_pos);
    
    float4 data = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 1));
    float3 base_color = data.xyz;
    float opacity = data.w;
    
    if (opacity < 0.01f)
        discard;
    
    data = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 2));
    float3 albedo = data.xyz;
    float metallic = data.w;
    
    data = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 3));
    float3 normal_vector = data.xyz;
    float roughness = data.w;
    
    data = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 4));
    float3 env_specular = data.xyz;
    float brdf_x = data.w;
    
    data = gbuffer.Sample(linear_clamp_sampler, float3(input.uv, 5));
    float3 irradiance = data.xyz;
    float brdf_y = data.w;
    
    float3 pbr_reflected_color = PBRLighting(normal_vector, view_vector, albedo, base_color, float4(world_pos, 1), metallic, roughness, env_specular, irradiance, float2(brdf_x, brdf_y));
    
    return float4(pbr_reflected_color, opacity);
}