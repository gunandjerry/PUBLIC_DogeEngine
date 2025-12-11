#pragma once
#include <string>
#include <deque>
#include "PhysXFramework.h"
#include "DogeDefines.h"
#include "PhysicsLayerManager.h"
#include "Vector3.h"
#include "RaycastResult.h"

// Todo
// 1. 그냥 유니티처럼 Object에 ObjectLayer말고 PhysicsLayer 하나 더 두고(enum으로), PhysicsManager가 그 Layer간의 충돌 여부 체크하고 Collider(Shape) 추가될 때마다 Object의 PhysicsLayer로 SetupFilter 호출하고 이런 식으로 ㄱ

DOGE_NAMESPACE_BEGIN

class PhysicsManager
{
	static px::PxFilterFlags DefaultPhysicsFilterShader(px::PxFilterObjectAttributes attributes0, px::PxFilterData filterData0, px::PxFilterObjectAttributes attributes1, px::PxFilterData filterData1, px::PxPairFlags& pairFlags, const void* constantBlock, px::PxU32 constantBlockSize);



	px::PxDefaultAllocator px_allocator_callback;
	px::PxDefaultErrorCallback px_error_callback;

	px::PxDefaultCpuDispatcher* px_dispatcher{ nullptr };
	px::PxFoundation* px_foundation{ nullptr };
	px::PxTolerancesScale px_tolerance_scale;
	px::PxPhysics* px_physics{ nullptr };

	// GPU 가속 사용시 필요
	px::PxCudaContextManager* px_cuda_manager{ nullptr };

	px::PxPvd* px_pvd{ nullptr };

	px::PxSceneDesc* default_scene_desc;

	// 물리 충돌 필터링 레이어
	PhysicsLayerManager* layer_manager{ nullptr };

public:
	PhysicsManager(const PhysicsManager&) = delete;
	PhysicsManager& operator=(const PhysicsManager&) = delete;
	PhysicsManager(bool use_gpu_acceleration = true);
	~PhysicsManager();

	
	px::PxDefaultCpuDispatcher* GetCpuDispatcher();
	px::PxFoundation* GetFoundation();
	px::PxTolerancesScale* GetToleranceScale();
	px::PxPhysics* GetPhysics();
	px::PxCudaContextManager* GetCudaContextManager() { return px_cuda_manager; }
	px::PxPvd* GetPVD();
	px::PxScene* CreatePxScene();
	void ConnectSceneWithPVD(px::PxScene* scene);

	PhysicsLayerManager& GetPhysicsLayerManager(){ return *layer_manager; }


	// 충돌 및 이벤트가 발생할 레이어 쌍 지정
public:
	void SetPhysicsLayer(class Object* object, uint physics_layer_slot);
	void SetPhysicsLayer(class Collider* collider, uint physics_layer_slot);



	// Queries
public:
	RaycastResult Raycast(Vector3 origin, Vector3 direction, float length, std::vector<class Object*> objects_to_ignore, uint MAX_HIT = 256);
};

DOGE_NAMESPACE_END