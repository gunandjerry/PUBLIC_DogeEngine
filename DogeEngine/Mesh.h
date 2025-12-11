#pragma once
#include <vector>
#include <map>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "Vertex.h"
#include "IMesh.h"

DOGE_NAMESPACE_BEGIN

class Mesh : public IMesh
{
	std::vector<Vertex> vertices;
	std::vector<DWORD> indices;
	std::map<std::string, class Bone*> boneMap; // 이름으로 찾을 때 쓰는 용도
	std::vector<class Bone*> boneVector; // 셰이더에 담고 소멸시킬 때 쓰는 용도

	BoundingBox aabb;

	ID3D11Buffer* vertexBuffer{ nullptr };
	ID3D11Buffer* indexBuffer{ nullptr };
	UINT vbStride{ 0 };
	UINT vbOffset{ 0 };

public:
	Mesh();
	~Mesh();

	void CreateBuffer();
private:
	void CreateVertexBuffer();
	void CreateIndexBuffer();


public:
	std::map<std::string, class Bone*>& GetBoneMap() { return boneMap; }
	std::vector<class Bone*>& GetBoneVector() { return boneVector; }
	std::vector<Vertex>& GetVerticeVector() { return vertices; }
	std::vector<DWORD>& GetIndexVector() { return indices; }


public:
	uint* GetVertexBufferStride() override { return &vbStride; }
	uint* GetVertexBufferOffset() override { return &vbOffset; }

	uint GetIndicesSize() override { return indices.size(); }
	BoundingBox& GetBoundingBox() { return aabb; }

	class ID3D11Buffer* GetVertexBuffer() override { return vertexBuffer; }
	class ID3D11Buffer* GetIndexBuffer() override { return indexBuffer; }
	class ID3D11Buffer** GetVertexBufferAddress() override { return &vertexBuffer; }
	class ID3D11Buffer** GetIndexBufferAddress() override { return &indexBuffer; }
};

DOGE_NAMESPACE_END

using Mesh = DogeEngine::Mesh;