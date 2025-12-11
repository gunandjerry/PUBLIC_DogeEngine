#include "ShaderDefines.fxh"
#include "Textures.fxh"
#include "Samplers.fxh"

struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float3 localPos : TEXCOORD;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    float4 skybox_color = skybox.SampleLevel(linear_wrap_sampler, input.localPos, 0);
    
    return pow(skybox_color, DIVIDE_GAMMA);
}