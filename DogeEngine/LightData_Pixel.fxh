#ifndef HEADER_GUARD_LIGHT_DATA
#define HEADER_GUARD_LIGHT_DATA

#include "ShaderDefines.fxh"


struct DirectionalLight
{
    float4 diffuse_color;
    float3 direction;
    float diffuse_intensity;
    
    matrix view_matrix;
    matrix projection_matrix;
};
cbuffer LightBuffer : register(b0)
{
    DirectionalLight directional_light[MAX_DIRECTIONAL_LIGHT];
    int directional_light_num;
    
    int shadow_mapping_directional_light_index;
    
    float2 padding;
}

#endif