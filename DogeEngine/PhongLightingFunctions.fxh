

//float SampleSpecularMap(float2 uv)
//{
//    if (material.use_specular_map)
//    {
//        return specular_map.Sample(linear_clamp_sampler, uv).r;
//    }
//    else
//    {
//        return 1.0f;
//    }
//}
//float GetShinessMult()
//{
//    return material.shiness_multiplier;
//}

//// Phong Lighting (Legacy Rendering)
//// 주변광(ambient) + 난반사(diffuse) + 정반사(specular)
//float4 GetPhongLightingColor(float2 uv, float3 normal, float3 tangent, float3 binormal, float3 to_camera)
//{
//    float alpha = GetOpacityAlpha(uv);
//    // 간단한 알파 테스팅 (나뭇잎같은 애들 용)
//    // Early Depth/Stencil Testing(culling)이 적용된 경우, PS로 들어오기 전에 깊이값/스텐실값을 카지고 우선 컬링을 실행하기 때문에 discard 키워드를 사용해선 안 된다?
//    // 일단 GPT 말로는 이렇다.
//    // 0. Early Z 기능은 현대 CPU가 대부분 지원하며, 픽셀은 그리지 않는 것이 최선이기 때문에, PS에 들어가기 전에 클리핑을 하는 것이다. CPU는 Early Z를 쓸 수 있을 때 알아서 사용한다.
//    // 1. DepthStencilDesc.DepthWriteMask가 D3D11_DEPTH_WRITE_MASK_ALL로 지정되어 있어야 CPU가 Early Z를 작동시킨다.
//    // 2. PS에서 깊이 SV_Depth 값을 수정하면 이전에 구한 Z값의 의미가 사라지므로 Early Z가 비활성화된다.
//    // 3. PS에서 discard나 픽셀 클리핑을 수행하면 이전에 구한 Z값의 의미가 사라지므로 Early Z가 비활성화된다. (알파테스트, 투명도 관련 로직도 이 경우에 해당)
//    if (alpha < 0.001f)
//        discard;
    
    
//    float4 albedo = material.albedo;
//    float4 base_color = SampleBaseColorMap(uv, true);
//    float3 bump_normal = GetNormalVector(normal, tangent, binormal, uv);
//    float specular_multiplier = SampleSpecularMap(uv);
    
    
//    float3 to_camera_normalized = normalize(to_camera);
//    float3 to_camera_length = length(to_camera);
//    float3 to_camera_length_modified = to_camera_length * 0.1f;
    
//    // 이 부분이 굉장히 애매함
//    float specular_attenuation_strength_modified = specular_light_attenuation * 0.1f;
    
//    float ambient_strength = ambient_light.intensity;
//    float4 ambient_color = ambient_light.color * ambient_strength;
    
//    float4 diffuse_color = 0;
//    float4 specular_color = 0;
//    for (int i = 0; i < directional_light_num; ++i)
//    {
//        float3 to_light = -normalize(directional_light[i].direction);
//        float3 reflected = normalize(reflect(directional_light[i].direction, normal));
        
//        float NdotL = dot(normal, to_light);
//        float RdotV = max(0.0f, dot(reflected, to_camera_normalized));
        
        
//        float diffuse_strength = directional_light[i].diffuse_intensity * saturate(NdotL);
//        float specular_strength = directional_light[i].specular_intensity * material.specular_multiplier * pow(saturate(RdotV), material.shiness_multiplier);
        
//        // Specular Highlight Attenuation
//        float attenuation = 1.0 / (1.0 + specular_attenuation_strength_modified * pow(to_camera_length_modified, 2));
//        specular_strength *= attenuation;
        
        
//        float4 _diffuse_color = directional_light[i].diffuse_color * diffuse_strength;
//        float4 _specular_color = directional_light[i].specular_color * specular_strength * specular_multiplier;
        
        
//        diffuse_color += _diffuse_color;
//        specular_color += _specular_color;
//    }
    
//    float4 reflected_color = ambient_color + diffuse_color + specular_color;
//    float4 emissive_color = SampleEmissiveMap(uv);
//    float4 final_color = base_color * diffuse_color * reflected_color + emissive_color;
    
//    // gamma decode
//    final_color = pow(final_color, DIVIDE_GAMMA);
    
//    final_color.a = alpha;
//    return final_color;
//}