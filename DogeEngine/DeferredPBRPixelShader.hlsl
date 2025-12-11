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

struct Output
{
    float4 target[DEFERRED_RENDER_TARGET_NUM] : SV_Target;
};

Output main(PS_INPUT input) : SV_TARGET
{
    Output output;
    
    float alpha = GetOpacityAlpha(input.uv);
    float3 base_color = SampleBaseColorMap(input.uv, true);
    float3 normal = GetNormalVector(input.normal, input.tangent, input.binormal, input.uv);
    float metallic = GetMetallic(input.uv);
    float roughness = GetRoughness(input.uv);
    
    float3 view_vector = normalize(input.to_camera);
    float3 view_reflected = reflect(-view_vector, normal);
    
    float3 env_specular_color = SampleEnvironmentSpecularMap(view_reflected, roughness);;
    float3 irradiance_color = SampleIrradianceMap(normal);
    float NdotV = max(0.0f, dot(normal, view_vector)); // = 법선벡터와 뷰벡터 사이의 각도
    float2 brdf_lookup = SampleBRDFLookupTable(NdotV, roughness);
    
    // 특정 요소를 안 쓰는 g버퍼라도 디버깅을 위해 1로 채워줍시다!
    
    // 0 - world_pos -> 뷰 행렬과 깊이값으로 구할 수 있으나 귀찮으므로
    output.target[0].xyz = input.world_pos;
    output.target[0].w = 1.0f;
    // 1 - base color rgb + opacity
    output.target[1].xyz = base_color;
    output.target[1].w = alpha;
    // 2 - albedo rgb + metallic
    output.target[2].xyz = material.albedo.rgb;
    output.target[2].w = metallic;
    // 3 - normal xyz + roughness
    output.target[3].xyz = normal;
    output.target[3].w = roughness;
    // 4 - env specular rgb + brdf look up x -> 메쉬에 따라 다른 환경맵을 입을 수 있어서 배정했는데, 다시 생각해보면 굳이 싶긴 함.
    output.target[4].xyz = env_specular_color;
    output.target[4].w = brdf_lookup.x;
    // 5 - irradiance rgb + brdf look up y
    output.target[5].xyz = irradiance_color;
    output.target[5].w = brdf_lookup.y;
    
    return output;
    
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