#include "ShaderDefines.fxh"
#include "BoneData.fxh"
#include "TransformData_Vertex.fxh"
#include "LightData_Vertex.fxh"


struct VS_INPUT
{
    float4 pos : SV_POSITION;
    float3 normal : NORMAL;
    float3 tangent : TANGENT;
    float3 binormal : BINORMAL;
    float2 uv : TEXCOORD0;

    uint bone_weights_num : TEXCOORD1;
    uint bone_indices[MAX_BONE_WEIGHT_NUM] : BLENDINDICES;
    float bone_weights[MAX_BONE_WEIGHT_NUM] : BLENDWEIGHT;
};

// 깊이값만 필요하니까 정점의 위치만 있으면 됨
struct PS_INPUT
{
    float4 pos : SV_POSITION;
};

PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    input.pos.w = 1.0f;
    
    
    // 본 스키닝
    float4 skinned_pos = float4(0, 0, 0, 0);
    // 본이 없는 경우, 그대로 전달
    if (input.bone_weights_num == 0 || bone_transform.num == 0)
    {
        skinned_pos = input.pos;
    }
    else // 본이 있는 경우, 본의 가중치를 반영함
    {
        for (int i = 0; i < input.bone_weights_num; ++i)
        {
            uint boneIdx = input.bone_indices[i];
            
            skinned_pos += mul(input.pos, bone_transform.transform[boneIdx]) * input.bone_weights[i];
        }
    }
    
    
    // 월드 변환
    output.pos = mul(skinned_pos, transform.world);
    output.pos = mul(output.pos, directional_light[shadow_mapping_directional_light_index].view_matrix);
    output.pos = mul(output.pos, directional_light[shadow_mapping_directional_light_index].projection_matrix);
    
    return output;
}