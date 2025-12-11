#include "PhysicsLayerManager.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

PhysicsLayerManager::PhysicsLayerManager()
{
}

void PhysicsLayerManager::SetCollision(uint layer_slot, bool enable, std::initializer_list<uint> target_layers)
{
	if (layer_slot == -1 || layer_slot >= SLOT_MAX)
	{
		Debug::LogError("Physics layer slot num is 32.");
		return;
	}

	if (enable == true)
	{
		for (uint target : target_layers)
		{
			if (target >= SLOT_MAX)
			{
				Debug::LogError("Physics layer slot num is 32.");
				continue;
			}
			collision_bitflag[layer_slot] |= (1 << target);
		}
	}
	else if (enable == false)
	{
		for (uint target : target_layers)
		{
			if (target >= SLOT_MAX)
			{
				Debug::LogError("Physics layer slot num is 32.");
				continue;
			}
			collision_bitflag[layer_slot] &= ~(1 << target);
		}
	}
}






uint PhysicsLayerManager::GetCollisionBitFlag(uint layer_slot)
{
	if (layer_slot >= SLOT_MAX)
	{
		Debug::LogError("Physics layer slot num is 32.");
		return 0;
	}

	return collision_bitflag[layer_slot];
}

bool PhysicsLayerManager::IsValidSlot(uint slot)
{
	if (slot < SLOT_MAX) return true;
	return false;
}

DOGE_NAMESPACE_END

