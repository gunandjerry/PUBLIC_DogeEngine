#pragma once
#include <vector>
#include "DogeDefines.h"
#include "Vector2.h"
#include "Vector3.h"

DOGE_NAMESPACE_BEGIN

struct BillboardVertex
{
	Vector3 position;
	Vector2 uv;

	BillboardVertex() : position{ 0.f, 0.f, 0.f }, uv{ 0.f, 0.f } {}
	BillboardVertex(Vector3 position, Vector2 uv) : position(position), uv(uv) {}
};

DOGE_NAMESPACE_END