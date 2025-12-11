#pragma once
#include <vector>
#include "DogeDefines.h"
#include "DirectXFramework.h"
#include "PhysXFramework.h"
#include "ParticleVertex.h"

DOGE_NAMESPACE_BEGIN

class Particle
{
	ID3D11Buffer* vertex_buffer{ nullptr };
	UINT vertex_num{ 0 };
	UINT vbStride{ 0 };
	UINT vbOffset{ 0 };
public:
	void CreateBuffer(std::vector<px::PxVec4>& positions, std::vector<float>& sizes);
	void UpdateBuffer(ID3D11DeviceContext* device_context, std::vector<px::PxVec4>& positions, std::vector<float>& sizes);

public:
	uint* GetVertexBufferStride() { return &vbStride; }
	uint* GetVertexBufferOffset() { return &vbOffset; }
	uint GetVertexNum() { return vertex_num; }

	ID3D11Buffer* GetVertexBuffer() { return vertex_buffer; }
	ID3D11Buffer** GetVertexBufferAddress() { return &vertex_buffer; }
};

DOGE_NAMESPACE_END