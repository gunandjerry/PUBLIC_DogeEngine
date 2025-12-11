#include "Collider.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

Collider::Collider()
{

}

Collider::~Collider()
{

}

void Collider::SetPhysicsMateiral(PhysicsMaterial* material)
{
	this->physics_material = material;

	UpdateShape();
	AttachShapeToActor();
}

void Collider::SetPhysicsLayer(uint physics_layer)
{
	Core::GetInstance().GetPhysicsManager().SetPhysicsLayer(this, physics_layer);
}

DOGE_NAMESPACE_END