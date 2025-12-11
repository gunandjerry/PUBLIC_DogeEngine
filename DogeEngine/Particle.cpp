#include "Particle.h"
#include "Core.h"
#include "RenderingManager.h"

DOGE_NAMESPACE_BEGIN

void Particle::CreateBuffer(std::vector<px::PxVec4>& positions, std::vector<float>& sizes)
{
	UINT vertexCount = positions.size();

	D3D11_BUFFER_DESC vbDesc{};
	vbDesc.ByteWidth = sizeof(ParticleVertex) * vertexCount;
	vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vbDesc.MiscFlags = 0;
	vbDesc.Usage = D3D11_USAGE_DYNAMIC;

	Core::GetInstance().GetRenderingManager().GetDevice()->CreateBuffer(&vbDesc, 0, &vertex_buffer);

	vbStride = sizeof(ParticleVertex);
	vbOffset = 0;
}

void Particle::UpdateBuffer(ID3D11DeviceContext* device_context, std::vector<px::PxVec4>& positions, std::vector<float>& sizes)
{
	std::vector<ParticleVertex> container;
	container.resize(positions.size());

	for (int i = 0; i < positions.size(); ++i)
	{
		container[i].position = { positions[i].x, positions[i].y, positions[i].z };
		container[i].size = sizes[i];
	}

	device_context->UpdateSubresource(vertex_buffer, 0, nullptr, &container, 0, 0);
}

DOGE_NAMESPACE_END