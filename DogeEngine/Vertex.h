#pragma once
#include <vector>
#include "DirectXFramework.h"
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "Vector3.h"
#include "Vector2.h"

DOGE_NAMESPACE_BEGIN

struct Vertex
{
	Vector3 position;
	Vector3 normal;
	Vector3 tangent;
	Vector3 binormal;
	Vector2 uv;

	// 최대 12개의 본까지만 전달됨
	unsigned int boneWeightsNum{ 0 };
	unsigned int boneIndices[MAX_BONE_WEIGHT_NUM];
	float boneWeights[MAX_BONE_WEIGHT_NUM];

	Vertex() : position{ 0.f, 0.f, 0.f }, normal{ 0.f, 0.f, 0.f }, tangent(0.f, 0.f, 0.f), binormal(0.f, 0.f, 0.f), uv { 0.f, 0.f } {}
	Vertex(Vector3 position, Vector3 normal, Vector3 tangent, Vector3 binormal, Vector2 uv) : position(position), uv(uv), tangent(tangent), binormal(binormal), normal(normal) {}
};


DOGE_NAMESPACE_END