#pragma once
#include <vector>
#include <map>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "SkyboxVertex.h"
#include "IMesh.h"

DOGE_NAMESPACE_BEGIN

class SkyboxMesh: public IMesh
{
	std::vector<SkyboxVertex> vertices;
	std::vector<DWORD> indices;

	ID3D11Buffer* vertexBuffer{ nullptr };
	ID3D11Buffer* indexBuffer{ nullptr };
	UINT vbStride{ 0 };
	UINT vbOffset{ 0 };

public:
	SkyboxMesh();
	~SkyboxMesh();

	void CreateBuffer();
private:
	void CreateVertexBuffer();
	void CreateIndexBuffer();


public:
	std::vector<SkyboxVertex>& GetVerticeVector() { return vertices; }
	std::vector<DWORD>& GetIndexVector() { return indices; }


public:
	uint* GetVertexBufferStride() override { return &vbStride; }
	uint* GetVertexBufferOffset() override { return &vbOffset; }

	uint GetIndicesSize() override { return indices.size(); }

	class ID3D11Buffer* GetVertexBuffer() override { return vertexBuffer; }
	class ID3D11Buffer* GetIndexBuffer() override { return indexBuffer; }
	class ID3D11Buffer** GetVertexBufferAddress() override { return &vertexBuffer; }
	class ID3D11Buffer** GetIndexBufferAddress() override { return &indexBuffer; }
};

DOGE_NAMESPACE_END