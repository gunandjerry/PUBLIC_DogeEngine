#include "TransformData_Vertex.fxh"

struct VS_INPUT
{
    float4 pos : SV_POSITION;
};
struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float3 localPos : TEXCOORD;
};


PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    
    float3 newPos = mul(input.pos.xyz, (float3x3) transform.view);
    output.pos = mul(float4(newPos, 1.0f), transform.projection);
    output.localPos = normalize(input.pos);
    
    return output;
}