#pragma once
#include <vector>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "BillboardVertex.h"
#include "IMesh.h"

DOGE_NAMESPACE_BEGIN

class BillboardMesh : public IMesh
{
	std::vector<BillboardVertex> vertices;
	std::vector<DWORD> indices;

	ID3D11Buffer* vertex_buffer{ nullptr };
	ID3D11Buffer* index_buffer{ nullptr };
	UINT vbStride{ 0 };
	UINT vbOffset{ 0 };

public:
	~BillboardMesh();


	void CreateBuffer();
private:
	void CreateVertexBuffer();
	void CreateIndexBuffer();

public:
	std::vector<BillboardVertex>& GetVerticeVector() { return vertices; }
	std::vector<DWORD>& GetIndexVector() { return indices; }


public:
	uint* GetVertexBufferStride() override { return &vbStride; }
	uint* GetVertexBufferOffset() override { return &vbOffset; }

	uint GetIndicesSize() override { return indices.size(); }

	class ID3D11Buffer* GetVertexBuffer() override { return vertex_buffer; }
	class ID3D11Buffer* GetIndexBuffer() override { return index_buffer; }
	class ID3D11Buffer** GetVertexBufferAddress() override { return &vertex_buffer; }
	class ID3D11Buffer** GetIndexBufferAddress() override { return &index_buffer; }
};

DOGE_NAMESPACE_END