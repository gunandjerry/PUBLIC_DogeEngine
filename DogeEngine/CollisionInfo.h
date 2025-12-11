#pragma once
#include <vector>
#include "DogeDefines.h"
#include "Vector3.h"

// Memo
// 1. 충돌점의 좌표 구하기는 비용이 매우 큼. 나중에 필요할 때 추가.

DOGE_NAMESPACE_BEGIN

struct CollisionInfo
{
	class Object* opponent{ nullptr };
	class Collider* my_collider{ nullptr };
	class Collider* opponents_collider{ nullptr };
};

DOGE_NAMESPACE_END

using CollisionInfo = DogeEngine::CollisionInfo;