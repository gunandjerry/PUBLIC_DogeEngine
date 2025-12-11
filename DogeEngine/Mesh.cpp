#include "Mesh.h"
#include "DirectXFramework.h"
#include "Core.h"
#include "RenderingManager.h"
#include "DebugManager.h"
#include "Bone.h"

DOGE_NAMESPACE_BEGIN

Mesh::Mesh()
{
}

Mesh::~Mesh()
{
	for (auto b : boneVector)
	{
		delete b;
	}

	SafeRelease(&vertexBuffer);
	SafeRelease(&indexBuffer);
}

void Mesh::CreateBuffer()
{
	SafeRelease(&vertexBuffer);
	SafeRelease(&indexBuffer);

	if (vertices.empty())
	{
		Debug::LogError("Requires at least one vertex.");
		return;
	}
	if (indices.empty())
	{
		Debug::LogError("Requires at least one index.");
		return;
	}

	CreateVertexBuffer();
	CreateIndexBuffer();
}


void Mesh::CreateVertexBuffer()
{
	Vertex* _vertices = &vertices[0];
	UINT vertexCount = vertices.size();

	D3D11_BUFFER_DESC vbDesc = {};
	vbDesc.ByteWidth = sizeof(Vertex) * vertexCount;
	vbDesc.CPUAccessFlags = 0;
	vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vbDesc.MiscFlags = 0;
	vbDesc.Usage = D3D11_USAGE_DEFAULT;

	D3D11_SUBRESOURCE_DATA vbData = {};
	vbData.pSysMem = _vertices;

	Core::GetInstance().GetRenderingManager().GetDevice()->CreateBuffer(&vbDesc, &vbData, &vertexBuffer);

	vbStride = sizeof(Vertex);
	vbOffset = 0;
}

void Mesh::CreateIndexBuffer()
{
	DWORD* _indices = &indices[0];
	UINT indexCount = indices.size();

	D3D11_BUFFER_DESC ibDesc = {};
	ibDesc.ByteWidth = sizeof(DWORD) * indexCount;
	ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	ibDesc.Usage = D3D11_USAGE_DEFAULT;

	D3D11_SUBRESOURCE_DATA ibData = {};
	ibData.pSysMem = _indices;
	Core::GetInstance().GetRenderingManager().GetDevice()->CreateBuffer(&ibDesc, &ibData, &indexBuffer);
}


DOGE_NAMESPACE_END