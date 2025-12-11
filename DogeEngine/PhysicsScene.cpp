#include "PhysicsScene.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "Scene.h"

DOGE_NAMESPACE_BEGIN

PhysicsSceneEventCallback PhysicsScene::physics_scene_event_callback;

PhysicsScene::PhysicsScene()
{
	scene = Core::GetInstance().GetPhysicsManager().CreatePxScene();
	scene->setSimulationEventCallback(&physics_scene_event_callback);

	controller_manager = PxCreateControllerManager(*scene);
}

PhysicsScene::~PhysicsScene()
{
	if (scene != nullptr) scene->release();
	if (controller_manager != nullptr) controller_manager->release();
}

void PhysicsScene::BindScene(Scene* scene)
{
	this->scene->userData = static_cast<void*>(scene);
}

void PhysicsScene::Update(float delta_time)
{
	scene->simulate(delta_time);
	scene->fetchResults(true);
	scene->fetchResultsParticleSystem();
}

DOGE_NAMESPACE_END

