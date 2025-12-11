#pragma once
#include "DogeDefines.h"
#include "DirectXFramework.h"
#include "Quaternion.h"
#include "Vector3.h"
#include "Matrix.h"

DOGE_NAMESPACE_BEGIN

struct BoneTransform
{
	Matrix localTransformMatrix{ }; // 현재 본의 변환 행렬
	Matrix globalTransformMatrix{ }; // 부모의 변환 행렬과 곱한 것

	// smooth animation blending용... 더 효율적인 방법을 찾아보자.
	Matrix preLocalTransformMatrix{};
	Vector3 prePosition{};
	Quaternion preRotation{};
	Vector3 preScale{};
};

DOGE_NAMESPACE_END