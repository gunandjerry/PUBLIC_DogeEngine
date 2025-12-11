#include "ComponentManager.h"
#include "Object.h"
#include "Scene.h"
#include "PhysicsActor.h"
#include "PhysicsScene.h"
#include "PhysicsManager.h"

DOGE_NAMESPACE_BEGIN

ComponentManager::ComponentManager(Object* owner)
{
	this->owner = owner;
}

ComponentManager::~ComponentManager()
{
	for (auto& p : components)
	{
		for (auto* comp : p.second)
		{
			delete comp;
		}
	}
}

void ComponentManager::OnAddCollider(Collider* collider)
{
	collider->SetSizeFollowingMesh();

	// 액터가 없다 -> 다른 콜라이더나 리지드바디도 없다.
	if (owner->physics_actor == nullptr)
	{
		owner->physics_actor = new PhysicsActor(owner, owner->transform->GetPosition(), owner->transform->GetRotation(), PhysicsActorType::StaticBody);

		for (auto& c : colliders)
		{
			c->AttachShapeToActor();
		}
	}
	else
	{
		collider->AttachShapeToActor();
	}

	collider->SetPhysicsLayer(owner->physics_layer);
}

void ComponentManager::OnAddRigidbody(Rigidbody* rb)
{
	bool actor_created = false;

	if (owner->physics_actor == nullptr)
	{
		owner->physics_actor = new PhysicsActor(owner, owner->transform->GetPosition(), owner->transform->GetRotation(), PhysicsActorType::DynamicBody);
		actor_created = true;
	}
	else
	{
		if (owner->physics_actor->GetActorType() == PhysicsActorType::StaticBody)
		{
			for (auto& collider : colliders)
			{
				collider->DetachShapeToActor();
			}

			delete owner->physics_actor;
			owner->physics_actor = new PhysicsActor(owner, owner->transform->GetPosition(), owner->transform->GetRotation(), PhysicsActorType::DynamicBody);
			actor_created = true;
		}
	}

	if (actor_created == true)
	{
		for (auto& collider : colliders)
		{
			collider->AttachShapeToActor();
		}
	}
}


DOGE_NAMESPACE_END

