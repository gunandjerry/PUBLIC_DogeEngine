#pragma once
#include "DogeDefines.h"
#include "Vector3.h"

DOGE_NAMESPACE_BEGIN

struct SkyboxVertex
{
	Vector3 position;

	SkyboxVertex() : position{ 0.f, 0.f, 0.f } {}
	SkyboxVertex(Vector3 position) : position(position) {}
};

DOGE_NAMESPACE_END