#include "Physics.h"
#include "Core.h"
#include "PhysicsManager.h"
#include "Object.h"

DOGE_NAMESPACE_BEGIN

RaycastResult Physics::Raycast(Vector3 origin, Vector3 direction, float length, bool return_on_first_contact)
{
	if (return_on_first_contact) {
		return Core::GetInstance().GetPhysicsManager().Raycast(origin, direction, length, {}, 1);
	}
	else {
		return Core::GetInstance().GetPhysicsManager().Raycast(origin, direction, length, {}, 256);
	}
}

RaycastResult Physics::Raycast(Vector3 origin, Vector3 direction, std::vector<Object*> objects_to_ignore, float length, bool return_on_first_contact)
{
	if (return_on_first_contact) {
		return Core::GetInstance().GetPhysicsManager().Raycast(origin, direction, length, objects_to_ignore, 1);
	}
	else {
		return Core::GetInstance().GetPhysicsManager().Raycast(origin, direction, length, objects_to_ignore, 256);
	}
}

DOGE_NAMESPACE_END