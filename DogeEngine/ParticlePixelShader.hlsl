#include "Samplers.fxh"
#include "Textures.fxh"

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float size : TEXCOORD0;
    float2 uv : TEXCOORD1;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    float4 color = particle.Sample(linear_clamp_sampler, input.uv);
    if (color.a < 0.001f) discard;

    return color;
}