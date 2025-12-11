#pragma once
#include <vector>
#include "DogeDefines.h"
#include "RaycastResult.h"

#undef max

DOGE_NAMESPACE_BEGIN

class Physics
{
public:
	static RaycastResult Raycast(Vector3 origin, Vector3 direction, float length = FLT_MAX, bool return_on_first_contact = false);
	static RaycastResult Raycast(Vector3 origin, Vector3 direction, std::vector<class Object*> objects_to_ignore, float length = FLT_MAX, bool return_on_first_contact = false);
};

DOGE_NAMESPACE_END

using Physics = DogeEngine::Physics;