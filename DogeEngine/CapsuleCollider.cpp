#include "CapsuleCollider.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "ResourceManager.h"
#include "PhysicsMaterial.h"
#include "PhysicsActor.h"
#include "Object.h"
#include "MeshRenderer.h"
#include "Mesh.h"
#include "DirectXFramework.h"
#include "Gizmo.h"

DOGE_NAMESPACE_BEGIN

CapsuleCollider::~CapsuleCollider()
{
	DetachShapeToActor();
}

void CapsuleCollider::SetSize(float body_height, float radius)
{
	this->body_height = body_height;
	this->radius = radius;
	UpdateShape();
	AttachShapeToActor();
}

void CapsuleCollider::SetSizeFollowingMesh()
{
	MeshRenderer* mRenderer = GetOwner()->GetComponent<MeshRenderer>();
	if (mRenderer == nullptr || mRenderer->mesh == nullptr)
	{
		UpdateShape();
		return;
	}

	Mesh* mesh = mRenderer->mesh;
	BoundingBox& bb = mesh->GetBoundingBox();

	radius = std::max<float>(bb.Extents.x, bb.Extents.z);
	body_height = (bb.Extents.y - radius) * 2;
	if (body_height < 0.0f) body_height = 0.0f;

	UpdateShape();
}

void CapsuleCollider::DrawBounds(Color color)
{
	BoundingOrientedBox bob;
	bob.Center = anchor;
	bob.Extents.x = radius;
	bob.Extents.y = body_height;
	bob.Extents.z = radius;
	bob.Transform(bob, GetOwner()->transform->GetWorldTransformMatrix());

	Gizmo::DrawBounds(bob, color);

	BoundingSphere bs;
	bs.Center = anchor;
	bs.Center.y += body_height * 0.5f;
	bs.Radius = radius;
	bs.Transform(bs, GetOwner()->transform->GetWorldTransformMatrix());

	Gizmo::DrawBounds(bs);

	bs.Center = anchor;
	bs.Center.y -= body_height * 0.5f;
	bs.Radius = radius;
	bs.Transform(bs, GetOwner()->transform->GetWorldTransformMatrix());

	Gizmo::DrawBounds(bs);
}

void CapsuleCollider::AttachShapeToActor()
{
	if (shape == nullptr)
	{
		Debug::LogError("PxShape not found.");
		return;
	}

	PhysicsActor* actor = GetOwner()->GetPhysicsActor();
	if (actor == nullptr)
	{
		Debug::LogError("PxActor not found.");
		return;
	}

	actor->GetActor()->attachShape(*shape);
}

void CapsuleCollider::UpdateShape()
{
	if (shape != nullptr)
	{
		DetachShapeToActor();
		shape->release();
	}

	px::PxPhysics* physics = Core::GetInstance().GetPhysicsManager().GetPhysics();

	Vector3 scale = GetOwner()->transform->GetScale();
	px::PxCapsuleGeometry geometry{ radius * std::max<float>(scale.x, scale.z), body_height * 0.5f * scale.y };

	PhysicsMaterial* pm = GetPhysicsMaterial();
	if (pm == nullptr)
	{
		pm = Core::GetInstance().GetResourceManager().GetDefaultPhysicsMaterial();
	}
	shape = physics->createShape(geometry, *pm->GetPxMaterial(), true);

	// 기본적으로 누운 채로 생성되므로 로컬 90도 회전
	px::PxTransform relative{ px::PxQuat{px::PxHalfPi, px::PxVec3(0, 0, 1) }};
	shape->setLocalPose(relative);
	shape->userData = static_cast<void*>(this);
}

void CapsuleCollider::DetachShapeToActor()
{
	if (shape == nullptr)
	{
		Debug::LogError("PxShape not found.");
		return;
	}

	PhysicsActor* actor = GetOwner()->GetPhysicsActor();
	if (actor == nullptr)
	{
		Debug::LogError("PxActor not found.");
		return;
	}

	actor->GetActor()->detachShape(*shape);
}

void CapsuleCollider::SetIsTrigger(bool is_trigger)
{
	this->is_trigger = is_trigger;
	if (shape == nullptr)
	{
		Debug::LogError("PxShape not found.");
		return;
	}

	shape->setFlag(px::PxShapeFlag::eSIMULATION_SHAPE, !is_trigger);
	shape->setFlag(px::PxShapeFlag::eTRIGGER_SHAPE, is_trigger);
}

DOGE_NAMESPACE_END