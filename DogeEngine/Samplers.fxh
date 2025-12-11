#ifndef HEADER_GUARD_SAMPLERS
#define HEADER_GUARD_SAMPLERS

SamplerState linear_wrap_sampler : register(s0);
SamplerState linear_clamp_sampler : register(s1);
SamplerComparisonState shadow_map_sampler : register(s2);

#endif