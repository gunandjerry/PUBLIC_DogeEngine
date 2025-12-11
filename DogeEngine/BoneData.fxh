#ifndef HEADER_GUARD_BONE_DATA
#define HEADER_GUARD_BONE_DATA

#include "ShaderDefines.fxh"


struct BoneTransform
{
    //float4x4 offsetTransform[MAX_BONE_NUM];
    float4x4 transform[MAX_BONE_NUM];
    int num;
};
cbuffer BoneTransformBuffer : register(b1)
{
    BoneTransform bone_transform;
};


#endif