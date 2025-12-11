#pragma once
#include "PhysXFramework.h"
#include "DogeDefines.h"
#include "PhysicsSceneEventCallback.h"

DOGE_NAMESPACE_BEGIN

class PhysicsScene
{
	static PhysicsSceneEventCallback physics_scene_event_callback;

	px::PxScene* scene{ nullptr };
	px::PxControllerManager* controller_manager{ nullptr };
public:
	PhysicsScene();
	PhysicsScene(const PhysicsScene&) = delete;
	PhysicsScene(PhysicsScene&&) = delete;
	~PhysicsScene();

    void BindScene(class Scene* scene);

	px::PxScene* GetScene() { return scene; }
	px::PxControllerManager* GetControllerManager() { return controller_manager; }

	void Update(float delta_time);
};

DOGE_NAMESPACE_END