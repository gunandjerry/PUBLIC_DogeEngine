#include "ParticleSystem.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "Scene.h"
#include "PhysicsScene.h"
#include "DebugManager.h"
#include "Random.h"
#include "TimeManager.h"

#include "RenderingManager.h"
#include "ResourceManager.h"

DOGE_NAMESPACE_BEGIN

ParticleSystem::ParticleSystem()
{
}

ParticleSystem::~ParticleSystem()
{
	particle_buffer->release();
	particle_system->release();
	particle_material->release();

	SafeDelete(&particle);
}

void ParticleSystem::OnFirstAttach()
{
	PhysicsManager& physics_manager = Core::GetInstance().GetPhysicsManager();
	px::PxPhysics* px_physics = physics_manager.GetPhysics();
	px::PxCudaContextManager* cuda_manager = physics_manager.GetCudaContextManager();
	if (cuda_manager == nullptr)
	{
		Debug::LogError("PxCudaContextManager not found.");
		return;
	}
	PhysicsScene* physics_scene = GetOwner()->GetOwner()->GetPhysicsScene();

	particle_system = px_physics->createPBDParticleSystem(*cuda_manager);
	particle_buffer = px_physics->createParticleBuffer(MAX_PARTICLE_NUM, MAX_PARTICLE_VOLUME, cuda_manager);
	physics_scene->GetScene()->addActor(*particle_system);

	particle_material = px_physics->createPBDMaterial(friction, damping, adhesion, viscosity, vorticity_confinement, surface_tension, cohesion, lift, drag, cfl_coefficient, gravity_scale);

	UpdateParticleSystem(cuda_manager);
	UpdateParticleBuffer(Core::GetInstance().GetRenderingManager().GetDeviceContext(), cuda_manager);

	particle_texture = Resource::GetDefaultTextureWhite();
}

void ParticleSystem::UpdateParticleSystem(px::PxCudaContextManager* cuda_manager)
{
	// 위치, 속도, 크기, 페이즈 초기화
	particle_positions.clear();
	if (spawn_radius > 0.0f)
	{
		particle_positions.reserve(particle_num);
		for (int i = 0; i < particle_num; ++i)
		{
			px::PxVec4 position{ anchor.x + Random::Range(0.0f, spawn_radius), anchor.y + Random::Range(0.0f, spawn_radius), anchor.z + Random::Range(0.0f, spawn_radius), 1.0f };
			particle_positions.push_back(position);
		}
	}
	else if (spawn_radius <= 0.0f)
	{
		particle_positions.resize(particle_num, { anchor.x, anchor.y, anchor.z, 1.0f });
	}

	particle_velocities.clear();
	particle_velocities.resize(particle_num, { 0, 0, 0, 0 });

	particle_phases.clear();
	particle_phases.resize(particle_num, 0);

	particle_sizes.clear();
	particle_sizes.resize(particle_num, init_size);

	px::PxVec4* positions = particle_buffer->getPositionInvMasses();
	cuda_manager->getCudaContext()->memcpyHtoDAsync((CUdeviceptr)positions, particle_positions.data(), particle_num * sizeof(px::PxVec4), 0);
	particle_buffer->raiseFlags(px::PxParticleBufferFlag::eUPDATE_POSITION);

	px::PxVec4* velocities = particle_buffer->getVelocities();
	cuda_manager->getCudaContext()->memcpyHtoDAsync((CUdeviceptr)velocities, particle_velocities.data(), particle_num * sizeof(px::PxVec4), 0);
	particle_buffer->raiseFlags(px::PxParticleBufferFlag::eUPDATE_VELOCITY);

	px::PxU32* phases = particle_buffer->getPhases();
	cuda_manager->getCudaContext()->memcpyHtoDAsync((CUdeviceptr)phases, particle_phases.data(), particle_num * sizeof(px::PxU32), 0);
	particle_buffer->raiseFlags(px::PxParticleBufferFlag::eUPDATE_PHASE);



	// 등록
	particle_buffer->setNbActiveParticles(particle_num);
	particle_system->addParticleBuffer(particle_buffer);

	float particle_spacing{ 0.01f }; // 입자 간 거리
	float particle_density{ 100.0f }; // 입자 밀도
	float rest_offset{ 0.5f * particle_spacing * 1.66667f };
	float solid_rest_offset{ rest_offset };
	float fluid_rest_offset{ rest_offset * 0.6f };

	particle_system->setRestOffset(rest_offset);
	particle_system->setContactOffset(rest_offset + 0.01f);
	particle_system->setParticleContactOffset(rest_offset + 0.02f);
	particle_system->setSolidRestOffset(solid_rest_offset);
	particle_system->setFluidRestOffset(fluid_rest_offset);

	if (particle) delete particle;
	particle = new Particle;
	particle->CreateBuffer(particle_positions, particle_sizes);
}

void ParticleSystem::UpdateParticleBuffer(ID3D11DeviceContext* device_context, px::PxCudaContextManager* cuda_manager)
{
	// 포지션 갱신
	//cuda_manager->acquireContext();

	px::PxVec4* positions = particle_buffer->getPositionInvMasses();
	cuda_manager->getCudaContext()->memcpyDtoHAsync(particle_positions.data(), (CUdeviceptr)positions, particle_num * sizeof(px::PxVec4), 0);

	//cuda_manager->releaseContext();

	// 사이즈 갱신
	if (size_decay_per_second > 0.0f)
	{
		float dt = Time::GetDeltaTime();
		for (int i = 0; i < particle_num; ++i)
		{
			particle_sizes[i] -= size_decay_per_second * dt;
		}
	}

	particle->UpdateBuffer(device_context, particle_positions, particle_sizes);
}

DOGE_NAMESPACE_END