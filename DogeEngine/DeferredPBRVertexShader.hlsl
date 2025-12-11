#include "ShaderDefines.fxh"
#include "BoneData.fxh"
#include "TransformData_Vertex.fxh"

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
    output.world_pos = mul(skinned_pos, transform.world); // 이 놈은 여러모로 요긴하게 쓰니까 따로 뺐음
    // Pixelization Sample // ceil(pos / 3.0f) * 3.0f 써도 된다.
    //float2 gridSize = float2(0.3f, 0.3f);
    //output.world_pos.xy = floor(output.world_pos.xy / gridSize) * gridSize;
    output.pos = mul(output.world_pos, transform.view);
    output.pos = mul(output.pos, transform.projection);
    
    
    
    // 텍스쳐 좌표
    output.uv = input.uv;
    
    
    
    
    
    
    // 노말 계산
    // 일반적으로 Skeletal Animation을 구현할 때, 노말 벡터는 본의 회전 방향만 고려한다. 스케일 변환은 무시하는 게 일반적? 어쨌든 이동 변환은 확실히 고려하지 않는다.
    float3 skinned_normal = float3(0, 0, 0);
    float3 skinned_tangent = float3(0, 0, 0);
    float3 skinned_binormal = float3(0, 0, 0);
    
    if (input.bone_weights_num == 0 || bone_transform.num == 0)
    {
        skinned_normal = input.normal;
        skinned_tangent = input.tangent;
        skinned_binormal = input.binormal;
    }
    else
    {
        for (int i = 0; i < input.bone_weights_num; ++i)
        {
            if (input.bone_weights[i] > 0.0f)
            {
                uint boneIdx = input.bone_indices[i];
                // 3x3 행렬로 잘라내서 이동 변환의 영향을 제거한다.
                float3x3 _transform = (float3x3) bone_transform.transform[boneIdx];
                skinned_normal += mul(input.normal, _transform) * input.bone_weights[i];
                skinned_tangent += mul(input.tangent, _transform) * input.bone_weights[i];
                skinned_binormal += mul(input.binormal, _transform) * input.bone_weights[i];
            }
        }
    }
    
    
    // 정규화는 쓰는 곳에서 알아서 하도록 합시다.
    output.normal = mul(skinned_normal, (float3x3) transform.world);
    output.tangent = mul(skinned_tangent, (float3x3) transform.world);
    output.binormal = mul(skinned_binormal, (float3x3) transform.world);
    
    output.to_camera = transform.camera_position - (float3) output.world_pos;
    
    return output;
}