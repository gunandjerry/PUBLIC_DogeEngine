#include "TransformData_Vertex.fxh"

struct VS_INPUT
{
    float4 pos : SV_POSITION;
    float size : TEXCOORD0;
};
struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float size : TEXCOORD0;
    float2 uv : TEXCOORD1;
};

PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = mul(input.pos, transform.world);
    output.pos = mul(input.pos, transform.view);
    output.pos = mul(input.pos, transform.projection);
    output.size = input.size;
    output.uv = float2(0, 0);
    
    return output;
}