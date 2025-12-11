#pragma once
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "DirectXFramework.h"
#include "Color.h"
#include "Vector3.h"

// Todo
// 1. 포인트 라이트 추가

DOGE_NAMESPACE_BEGIN

struct LightDataContainer
{
	struct DirectionalLightData
	{
		Color color;
		Vector3 direction;
		float intensity;

		XMMATRIX view_transform;
		XMMATRIX projection_transform;
	} directional_light[MAX_DIRECTIONAL_LIGHT];
	int directional_light_num;

	int shadow_mapping_directional_light_index;

	float padding[2];
};

DOGE_NAMESPACE_END