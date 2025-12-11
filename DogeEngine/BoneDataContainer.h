#pragma once
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "DirectXFramework.h"
#include "Matrix.h"

DOGE_NAMESPACE_BEGIN

struct BoneDataContainer
{
	Matrix bone_transform[MAX_BONE_NUM];
	int bone_num;

	float padding[3];
};

DOGE_NAMESPACE_END