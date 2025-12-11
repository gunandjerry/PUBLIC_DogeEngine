#ifndef HEADER_GUARD_TRANSFORM_DATA_VERTEX
#define HEADER_GUARD_TRANSFORM_DATA_VERTEX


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


#endif