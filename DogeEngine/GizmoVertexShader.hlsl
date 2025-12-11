struct VS_INPUT
{
    float4 pos : SV_POSITION;
    float4 color : COLOR0;
};

struct Transform
{
    matrix world;
    matrix worldInverse;
    matrix view;
    matrix viewInverse;
    matrix projection;
    matrix projectionInverse;
    float3 camera_position;
    
    float padding;
};
cbuffer TransformationBuffer : register(b0)
{
    Transform transform;
};

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float4 color : COLOR0;
};

PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    
    output.pos = mul(input.pos, transform.world);
    output.pos = mul(output.pos, transform.view);
    output.pos = mul(output.pos, transform.projection);
    output.color = input.color;
    
    return output;
}