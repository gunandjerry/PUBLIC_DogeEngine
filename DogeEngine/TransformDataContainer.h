#pragma once
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "DirectXFramework.h"
#include "Vector3.h"

DOGE_NAMESPACE_BEGIN

struct TransformDataContainer
{
	XMMATRIX world_transform;
	XMMATRIX inverse_world_transform;
	XMMATRIX view_transform;
	XMMATRIX inverse_view_transform;
	XMMATRIX projection_transform;
	XMMATRIX inverse_projection_transform;
	Vector3 camera_position;

	float padding;
};

DOGE_NAMESPACE_END