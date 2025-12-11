#include "TransformData_Vertex.fxh"

struct VS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};
struct PS_INPUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD;
};


PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    
    input.pos.w = 1.0f;
    
    float4 billboard_center_local_pos = float4(0, 0, 0, 1);
    float4 billboard_center_world_pos = mul(billboard_center_local_pos, transform.world);
    float3 to_cam = normalize(billboard_center_world_pos.xyz - transform.camera_position);
    
    // 카메라 방향 벡터를 회전 행렬로 변환
    float4x4 cam_rotation_mat;
    
    // 카메라 위치 기반 (시선 방향 무관)
    //float3 up_vec = float3(0, 1, 0);
    //float3 rot_m_2 = to_cam;
    //float3 rot_m_0 = normalize(cross(up_vec, rot_m_2));
    //float3 rot_m_1 = cross(rot_m_2, rot_m_0);
    //cam_rotation_mat[0] = float4(rot_m_0.x, rot_m_1.x, rot_m_2.x, 0);
    //cam_rotation_mat[1] = float4(rot_m_0.y, rot_m_1.y, rot_m_2.y, 0);
    //cam_rotation_mat[2] = float4(rot_m_0.z, rot_m_1.z, rot_m_2.z, 0);
    //cam_rotation_mat[3] = float4(0, 0, 0, 1);
    
    // 카메라 시선 기반
    cam_rotation_mat[0] = float4(transform.view._m00, transform.view._m10, transform.view._m20, 0);
    cam_rotation_mat[1] = float4(transform.view._m01, transform.view._m11, transform.view._m21, 0);
    cam_rotation_mat[2] = float4(transform.view._m02, transform.view._m12, transform.view._m22, 0);
    cam_rotation_mat[3] = float4(0, 0, 0, 1);
    
    
    // 월드 공간에서 회전행렬 계산 후 다시 로컬 공간으로 복귀
    output.pos = mul(input.pos, transform.world);
    output.pos = mul(output.pos, cam_rotation_mat);
    //output.pos = mul(output.pos, transform.worldInverse); // 쓸데없는 과정
    // 블로그에선 여기서 행렬에 transpose를 하는데, 위에서 cam_rotation_mat을 행우선행렬로 생성해서 그럼, 바보
    
    output.pos.w = 1;
    //output.pos = mul(output.pos, transform.world);
    output.pos = mul(output.pos, transform.view);
    output.pos = mul(output.pos, transform.projection);
    
    output.uv = input.uv;
    
    return output;
}