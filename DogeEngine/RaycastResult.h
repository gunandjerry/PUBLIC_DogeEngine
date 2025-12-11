#pragma once
#include <vector>
#include "DogeDefines.h"
#include "Vector3.h"

DOGE_NAMESPACE_BEGIN

struct RaycastHit
{
	// 충돌한 콜라이더가 부착된 오브젝트
	class Object* object{ nullptr };
	// 선분과 충돌한 콜라이더
	class Collider* collider{ nullptr };
	// 충돌 월드 좌표
	Vector3 position;
	// ray origin으로부터의 거리
	float distance;
};

struct RaycastResult
{
	std::vector<RaycastHit> hits;
};

DOGE_NAMESPACE_END

using RaycastHit = DogeEngine::RaycastHit;
using RaycastResult = DogeEngine::RaycastResult;