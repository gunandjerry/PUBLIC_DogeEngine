#pragma once
#include <vector>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "Vector3.h"
#include "Color.h"
#include "DogeShaderDefines.h"

DOGE_NAMESPACE_BEGIN

struct GizmoVertex
{
	Vector3 position;
	Color color;

	GizmoVertex() : position{ 0.f, 0.f, 0.f }, color{ 1.f, 1.f, 1.f, 1.f } {}
	GizmoVertex(Vector3 position, Color color) : position(position), color(color) {}
};

DOGE_NAMESPACE_END