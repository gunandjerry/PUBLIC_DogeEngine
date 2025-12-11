#pragma once
#include <numeric>
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class PhysicsLayerManager
{
	static constexpr int SLOT_MAX{ 32 };

	uint collision_bitflag[SLOT_MAX]{ INT_MAX, };
public:
	PhysicsLayerManager();
public:
	void SetCollision(uint layer_slot, bool enable, std::initializer_list<uint> target_layers);


public:
	uint GetCollisionBitFlag(uint layer_slot);
	bool IsValidSlot(uint slot);
};

DOGE_NAMESPACE_END