#pragma once
#include <vector>
#include "DogeDefines.h"
#include "PhysXFramework.h"
#include "Component.h"
#include "Texture.h"
#include "Vector3.h"
#include "Particle.h"

DOGE_NAMESPACE_BEGIN

class ParticleSystem : public Component
{
	friend class Object;

	static constexpr uint MAX_PARTICLE_NUM{ 10000 };
	static constexpr uint MAX_PARTICLE_VOLUME{ 10 };

	px::PxPBDParticleSystem* particle_system{ nullptr };
	px::PxParticleBuffer* particle_buffer{ nullptr };
	px::PxPBDMaterial* particle_material{ nullptr };
	Particle* particle{ nullptr };

	Texture* particle_texture{ nullptr };
	uint particle_num{ 100 };
	uint particle_volume{ 10 };
	Vector3 anchor{ 0, 0, 0 };
	float spawn_radius{ 5.0f }; // 생성 반경 반지름
	std::vector<px::PxVec4> particle_positions;
	std::vector<px::PxVec4> particle_velocities;
	std::vector<px::PxU32> particle_phases;
	std::vector<float> particle_sizes;

	float friction{ 0.1f }; // 마찰계수
	float damping{ 0.05f }; // 감쇠계수
	float adhesion{ 0.0f }; // 접착력
	float viscosity{ 0.01f }; // 점성
	float vorticity_confinement{ 0.9f }; // 와도 제한
	float surface_tension{ 0.1f }; // 표면 장력
	float cohesion{ 0.7f }; // 결합력
	float lift{ 0.5f }; // 상승 힘
	float drag{ 0.1f }; // 공기 저항
	float cfl_coefficient{ 1.0f }; // CFL 계수
	float gravity_scale{ 0.0f }; // 중력 계수

	float init_size{ 1.0f };
	float size_decay_per_second{ 0.25f };

public:
	ParticleSystem();
	~ParticleSystem();
	void OnFirstAttach() override;

	void UpdateParticleSystem(px::PxCudaContextManager* cuda_manager);
	void UpdateParticleBuffer(ID3D11DeviceContext* device_context, px::PxCudaContextManager* cuda_manager);

	Particle* GetParticle() { return particle; }
	Texture* GetParticleTexture() { return particle_texture; }
};

DOGE_NAMESPACE_END

using ParticleSystem = DogeEngine::ParticleSystem;