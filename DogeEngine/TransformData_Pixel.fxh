#ifndef HEADER_GUARD_TRANSFORM_DATA_PIXEL
#define HEADER_GUARD_TRANSFORM_DATA_PIXEL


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
cbuffer TransformationBuffer : register(b2)
{
    Transform transform;
};


#endif