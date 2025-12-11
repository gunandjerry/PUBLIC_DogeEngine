#pragma once
#include "DogeDefines.h"
#include "Collider.h"


// Memo
// 1. PxHeightField는 아예 다른 종류


DOGE_NAMESPACE_BEGIN

class TerrainCollider : public Collider
{
public:

	virtual void SetSizeFollowingMesh() override {}
	virtual void AttachShapeToActor() override {}
	virtual void UpdateShape() override {}
	virtual void DetachShapeToActor() override {}
	virtual void SetIsTrigger(bool is_trigger) override {}
};

DOGE_NAMESPACE_END