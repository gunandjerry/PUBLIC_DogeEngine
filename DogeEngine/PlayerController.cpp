#include "PlayerController.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "CapsuleCollider.h"
#include "Object.h"
#include "DebugManager.h"
#include "ResourceManager.h"
#include "Scene.h"
#include "PhysicsScene.h"
#include "PhysicsActor.h"
#include "TimeManager.h"
#include "MeshRenderer.h"
#include "Physics.h"

DOGE_NAMESPACE_BEGIN

PlayerController::~PlayerController()
{
	if (PhysicsActor* actor = GetOwner()->GetPhysicsActor(); actor != nullptr)
	{
		delete actor;
		GetOwner()->physics_actor = nullptr;
	}
	if (controller == nullptr) controller->release();
}

void PlayerController::OnFirstAttach()
{
	/*if (GetOwner()->HasComponent<Rigidbody>())
	{
		Debug::LogAlert("PlayerController automatically creates a Kinematic actor. If you attach it with a Rigidbody, the Actor will be duplicated.");
	}
	if (GetOwner()->HasComponent<CapsuleCollider>())
	{
		Debug::LogAlert("PlayerController automatically creates a capsule shape. If you attach it with a CapsuleCollider, the shape will be duplicated.");
	}*/

	MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer != nullptr && mRenderer->mesh != nullptr)
	{
		Mesh* mesh = mRenderer->mesh;
		BoundingBox& bb = mesh->GetBoundingBox();

		radius = std::max<float>(bb.Extents.x, bb.Extents.z);
		height = bb.Extents.y * 2 - radius;
		if (height < 0.0f) height = 0.0f;
	}

	UpdateShape();
}

void PlayerController::OnMultipleAttach()
{
	Debug::Throw("PlayerController component cannot be added duplicately.");
}

void PlayerController::SetSize(float height, float radius)
{
	this->height = height;
	this->radius = radius;
	UpdateShape();
}

void PlayerController::UpdateShape()
{
	if (controller != nullptr)
	{
		controller->release();
	}
	if (GetOwner()->physics_actor != nullptr)
	{
		delete GetOwner()->physics_actor;
	}

	if (material == nullptr)
	{
		material = Resource::GetDefaultPhysicsMaterial();
	}

	Vector3 scale = GetOwner()->transform->GetScale();
	px::PxCapsuleControllerDesc desc;
	desc.height = height * scale.y;
	desc.radius = radius * std::max<float>(scale.x, scale.z);
	desc.position = px::PxExtendedVec3{ 0, 0, 0 };
	desc.material = material->GetPxMaterial();
	desc.density = density;
	desc.contactOffset = contact_offset;
	desc.slopeLimit = slope_limit;
	desc.stepOffset = step_offset;

	px::PxControllerManager* controller_manager = GetOwner()->GetOwner()->GetPhysicsScene()->GetControllerManager();
	controller = static_cast<px::PxCapsuleController*>(controller_manager->createController(desc));
	SetPosition(GetOwner()->transform->GetPosition());
	controller->getActor()->userData = static_cast<void*>(GetOwner());

	GetOwner()->physics_actor = new PhysicsActor(this);
}

void PlayerController::SetPosition(Vector3 position)
{
	controller->setPosition(px::PxExtendedVec3{ position.x, position.y, position.z });
}

Vector3 PlayerController::GetPosition()
{
	px::PxExtendedVec3 pos = controller->getPosition();
	return Vector3{ (float)pos.x, (float)pos.y, (float)pos.z };
}

void PlayerController::Move(Vector3 movement)
{
	//float dt = Time::GetDeltaTime();
	//px::PxControllerCollisionFlags collisionFlags = controller->move(movement * dt, 0.0001f, dt, px::PxControllerFilters());

	AddVelocity(movement);
}

void PlayerController::Jump(float power)
{
	AddVelocity({ 0, power, 0});
}

void PlayerController::AddVelocity(Vector3 velocity)
{
	this->velocity += velocity;
}

void PlayerController::CalculateVelocity()
{
	float dt = Time::GetDeltaTime();
	velocity += gravity * dt;
	Vector3 movement = velocity * dt;

	px::PxControllerCollisionFlags collisionFlags = controller->move(movement, 0.0001f, dt, px::PxControllerFilters());

	// 충돌로 인해 땅에 닿았는지 확인
	if (collisionFlags & px::PxControllerCollisionFlag::eCOLLISION_DOWN)
	{
		velocity.y = 0.0f;
		is_ground = true;
	}
	else
	{
		is_ground = false;

		if (slide_down_slope)
		{
			Vector3 objPos = GetOwner()->transform->GetPosition();
			Vector3 objScale = GetOwner()->transform->GetScale();
			Vector3 bottom = GetOwner()->transform->GetPosition();
			bottom.y -= height * objScale.y * 0.5f;
			bottom.y -= radius * std::max<float>(objScale.x, objScale.z);
			bottom.y -= 0.001f;
			RaycastResult result = Physics::Raycast(bottom, Vector3{ 0, -1, 0 }, slide_down_slope_maximum_distance, true);
			if (!result.hits.empty())
			{
				float dist = result.hits[0].distance;
				collisionFlags = controller->move(px::PxVec3{ 0, -dist, 0 }, 0.0001f, dt, px::PxControllerFilters());
				if (collisionFlags & px::PxControllerCollisionFlag::eCOLLISION_DOWN)
				{
					velocity.y = 0.0f;
					is_ground = true;
				}
			}
		}
	}
}

void PlayerController::ResetMovementVelocity()
{
	velocity.x = 0.0f;
	velocity.z = 0.0f;
}

DOGE_NAMESPACE_END

