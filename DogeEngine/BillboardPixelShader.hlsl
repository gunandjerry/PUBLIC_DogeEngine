#include "ShaderDefines.fxh"
#include "Textures.fxh"

SamplerState linear_wrap_sampler : register(s0);


struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    float4 billboard_color = billboard.Sample(linear_wrap_sampler, input.uv);
    if (billboard_color.a < 0.01f)
        discard;
    
    return pow(billboard_color, DIVIDE_GAMMA);
}