#pragma once
#include <vector>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "Vector3.h"
#include "Vector2.h"

DOGE_NAMESPACE_BEGIN

struct ParticleVertex
{
	Vector3 position;
	float size;

	ParticleVertex() : position{ 0.f, 0.f, 0.f }, size{ 1.f } {}
	ParticleVertex(Vector3 position, float size) : position(position), size(size) {}
};


DOGE_NAMESPACE_END