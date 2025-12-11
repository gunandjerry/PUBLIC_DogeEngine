#include <Windows.h>
#include "PhysicsManager.h"
#include "Core.h"
#include "Object.h"
#include "Collider.h"
#include "DebugManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "PhysicsScene.h"
#include "ExceptObjectsQueryFilterCallback.h"

DOGE_NAMESPACE_BEGIN

PhysicsManager::PhysicsManager(bool use_gpu_acceleration)
{
	// create foundation
	px_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, px_allocator_callback, px_error_callback);
	if (!px_foundation) throw("PxCreateFoundation failed!");

	// (optional) connect with pvd
	// pvd 객체는 PxPhysics가 생성되기 전에 먼저 생성되어야 한다.
//#ifdef _DEBUG
	px_pvd = px::PxCreatePvd(*px_foundation);
	px::PxPvdTransport* transport = px::PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10); // PVD는 5425 포트를 사용함.
	px_pvd->connect(*transport, px::PxPvdInstrumentationFlag::eALL);
//#endif

	// set tolerance scale
	px_tolerance_scale.length = 100;
	px_tolerance_scale.speed = 981;

	// create physics
	px_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *px_foundation, px_tolerance_scale, true, px_pvd);

	// initialize PhysX Extensions
	PxInitExtensions(*px_physics, px_pvd);

	// create cpu dispatcher ~ CPU 연산시 멀티스레딩 구현
	SYSTEM_INFO sysinfo;
	GetSystemInfo(&sysinfo);
	unsigned int logicalCoreNum = sysinfo.dwNumberOfProcessors;
	px_dispatcher = px::PxDefaultCpuDispatcherCreate(logicalCoreNum / 2);

	// GPU CUDA Context Manager
	px::PxCudaContextManagerDesc cudaContextManagerDesc;
	px::PxCudaContextManager* cudaContextManager = PxCreateCudaContextManager(*px_foundation, cudaContextManagerDesc, PxGetProfilerCallback());
	if (cudaContextManager && !cudaContextManager->contextIsValid())
	{
		PX_RELEASE(cudaContextManager);
		Debug::Throw("Failed to initialize cuda context.");
	}
	

	if (use_gpu_acceleration)
	{
		// GPU 가속을 사용하면 CPU를 썼을 때보다 결과가 많이 다르고 불안정하다.
		// 물리가 중요하지 않은 게임은 별 문제 없겠지만, 물리가 중요한 게임에는 못 쓸 듯.
		px::PxCudaContextManagerDesc px_cuda_desc{};
		px_cuda_manager = PxCreateCudaContextManager(*px_foundation, px_cuda_desc, PxGetProfilerCallback());
		px::PxCudaContext* cc = px_cuda_manager->getCudaContext();
		//cc->setAbortMode(true);

		default_scene_desc = new px::PxSceneDesc(px_physics->getTolerancesScale());
		default_scene_desc->gravity = px::PxVec3(0.0f, -9.81f, 0.0f);
		default_scene_desc->cpuDispatcher = px_dispatcher;
		// default_scene_desc->filterShader = px::PxDefaultSimulationFilterShader; // 이거 콜백 호출 안 함
		default_scene_desc->filterShader = DefaultPhysicsFilterShader;
		default_scene_desc->cudaContextManager = px_cuda_manager;
		default_scene_desc->flags |= px::PxSceneFlag::eENABLE_GPU_DYNAMICS;
		default_scene_desc->broadPhaseType = px::PxBroadPhaseType::eGPU;
	}
	else
	{
		default_scene_desc = new px::PxSceneDesc(px_physics->getTolerancesScale());
		default_scene_desc->gravity = px::PxVec3(0.0f, -9.81f, 0.0f);
		default_scene_desc->cpuDispatcher = px_dispatcher;
		// default_scene_desc->filterShader = px::PxDefaultSimulationFilterShader; // 이거 콜백 호출 안 함
		default_scene_desc->filterShader = DefaultPhysicsFilterShader;
	}



	layer_manager = new PhysicsLayerManager();
}

px::PxFilterFlags PhysicsManager::DefaultPhysicsFilterShader(px::PxFilterObjectAttributes attributes0, px::PxFilterData filterData0, px::PxFilterObjectAttributes attributes1, px::PxFilterData filterData1, px::PxPairFlags& pairFlags, const void* constantBlock, px::PxU32 constantBlockSize)
{
	pairFlags = px::PxPairFlag::eCONTACT_DEFAULT;

	pairFlags |= px::PxPairFlag::eNOTIFY_TOUCH_FOUND;
	//pairFlags |= px::PxPairFlag::eNOTIFY_TOUCH_PERSISTS; // 충돌 유지 상태는 별도로 상태 저장하고 매 프레임 호출하는 방식으로
	pairFlags |= px::PxPairFlag::eNOTIFY_TOUCH_LOST;



	return px::PxFilterFlag::eDEFAULT;
}

PhysicsManager::~PhysicsManager()
{
	delete default_scene_desc;

	// 작동하는지 확인 안 됨
	if (px_physics) px_physics->release();
	if (px_dispatcher) px_dispatcher->release();
	if (px_pvd) px_pvd->release();
	if (px_foundation) px_foundation->release();
	
	SafeDelete(&layer_manager);
}

px::PxDefaultCpuDispatcher* PhysicsManager::GetCpuDispatcher()
{
	return px_dispatcher;
}

px::PxFoundation* PhysicsManager::GetFoundation()
{
	return px_foundation;
}

px::PxTolerancesScale* PhysicsManager::GetToleranceScale()
{
	return &px_tolerance_scale;
}

px::PxPhysics* PhysicsManager::GetPhysics()
{
	return px_physics;
}

px::PxPvd* PhysicsManager::GetPVD()
{
	return px_pvd;
}

px::PxScene* PhysicsManager::CreatePxScene()
{
	px::PxScene* scene = px_physics->createScene(*default_scene_desc);
#ifdef _DEBUG
	ConnectSceneWithPVD(scene);
#endif
	
	return scene;
}

void PhysicsManager::ConnectSceneWithPVD(px::PxScene* scene)
{
	px::PxPvdSceneClient* px_pvd_client = scene->getScenePvdClient();
	if (px_pvd_client)
	{
		px_pvd_client->setScenePvdFlag(px::PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true);
		px_pvd_client->setScenePvdFlag(px::PxPvdSceneFlag::eTRANSMIT_CONTACTS, true);
		px_pvd_client->setScenePvdFlag(px::PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true);
	}
}








void PhysicsManager::SetPhysicsLayer(Object* object, uint physics_layer_slot)
{
	bool is_valid = layer_manager->IsValidSlot(physics_layer_slot);
	if (is_valid == false)
	{
		Debug::LogError("Invalid physics slot.");
		return;
	}

	px::PxU32 my_layer = (1 << physics_layer_slot);
	px::PxU32 collision = layer_manager->GetCollisionBitFlag(physics_layer_slot);
	px::PxFilterData filter_data;
	filter_data.word0 = my_layer;
	filter_data.word1 = collision;

	std::vector<Collider*> colliders = object->GetComponents<Collider>();
	for (Collider* collider : colliders)
	{
		collider->shape->setSimulationFilterData(filter_data);
		collider->physics_layer_slot = physics_layer_slot;
	}
	
	object->physics_layer = physics_layer_slot;
}
void PhysicsManager::SetPhysicsLayer(Collider* collider, uint physics_layer_slot)
{
	bool is_valid = layer_manager->IsValidSlot(physics_layer_slot);
	if (is_valid == false)
	{
		Debug::LogError("Invalid physics slot.");
		return;
	}

	px::PxU32 my_layer = (1 << physics_layer_slot);
	px::PxU32 collision = layer_manager->GetCollisionBitFlag(physics_layer_slot);
	px::PxFilterData filter_data;
	filter_data.word0 = my_layer;
	filter_data.word1 = collision;

	collider->shape->setSimulationFilterData(filter_data);
	collider->physics_layer_slot = physics_layer_slot;
}

RaycastResult PhysicsManager::Raycast(Vector3 origin, Vector3 direction, float length, std::vector<class Object*> objects_to_ignore, uint MAX_HIT)
{
	if (MAX_HIT == 0) return {};

	px::PxScene* scene = Core::GetInstance().GetSceneManager().GetCurrentScene()->GetPhysicsScene()->GetScene();

	Vector3 _direction = direction.Normalize();
	px::PxHitFlags hit_flag;
	RaycastResult result;
	if (MAX_HIT > 1)
	{
		// 여러 개의 충돌을 동시에 감지하는 경우 'touch'라는 멤버에 각각의 충돌 정보가 담긴다.
		hit_flag.raise(px::PxHitFlag::eMESH_MULTIPLE);
		std::vector<px::PxRaycastHit> px_hits;
		px_hits.reserve(MAX_HIT);

		px::PxRaycastBuffer buffer(px_hits.data(), MAX_HIT);

		bool is_hit{ false };
		if (objects_to_ignore.empty()) {
			is_hit = scene->raycast(origin, _direction, length, buffer, hit_flag);
		}
		else {
			std::vector<void*> ignore_list;
			for (Object* obj : objects_to_ignore) {
				ignore_list.push_back(obj);
			}
			ExceptObjectsQueryFilterCallback filterCallback(ignore_list);
			px::PxQueryFilterData queryFilterData;
			queryFilterData.flags.raise(px::PxQueryFlag::ePREFILTER);
			is_hit = scene->raycast(origin, _direction, length, buffer, hit_flag, queryFilterData, &filterCallback);
		}

		if (is_hit == false) return result;

		for (int i = 0; i < buffer.getNbTouches(); ++i)
		{
			px::PxRaycastHit px_hit = buffer.getTouch(i);
			RaycastHit hit;
			hit.collider = static_cast<Collider*>(px_hit.shape->userData);
			hit.object = static_cast<Object*>(px_hit.actor->userData);
			hit.position = px_hit.position;
			hit.distance = px_hit.distance;

			result.hits.push_back(hit);
		}

		return result;
	}
	else if (MAX_HIT == 1)
	{
		// 단일 충돌에 대해서만 처리하는 경우, 가장 가까운 충돌 정보가 담기는 'block'만 있으면 되므로 별도로 PxRaycastBuffer의 공간을 마련할 필요 없다.
		hit_flag.raise(px::PxHitFlag::eDEFAULT);
		px::PxRaycastBuffer buffer;

		bool is_hit{ false };
		if (objects_to_ignore.empty()) {
			is_hit = scene->raycast(origin, _direction, length, buffer, hit_flag);
		}
		else {
			std::vector<void*> ignore_list;
			for (Object* obj : objects_to_ignore) {
				ignore_list.push_back(obj);
			}
			ExceptObjectsQueryFilterCallback filterCallback(ignore_list);
			px::PxQueryFilterData queryFilterData;
			queryFilterData.flags.raise(px::PxQueryFlag::ePREFILTER);
			is_hit = scene->raycast(origin, _direction, length, buffer, hit_flag, queryFilterData, &filterCallback);
		}

		if (is_hit == false) return result;

		px::PxRaycastHit px_hit = buffer.block;
		RaycastHit hit;
		hit.collider = static_cast<Collider*>(px_hit.shape->userData);
		hit.object = static_cast<Object*>(px_hit.actor->userData);
		hit.position = px_hit.position;
		hit.distance = px_hit.distance;
		result.hits.push_back(hit);

		return result;
	}
}

DOGE_NAMESPACE_END