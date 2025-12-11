#pragma once
#include <vector>
#include "PhysXFramework.h"

class ExceptObjectsQueryFilterCallback : public px::PxQueryFilterCallback
{
    std::vector<void*> objects_address_to_ignore;

public:
    ExceptObjectsQueryFilterCallback(const std::vector<void*>& ignore_list) : objects_address_to_ignore(ignore_list) {}

    virtual px::PxQueryHitType::Enum preFilter(const px::PxFilterData& filterData, const px::PxShape* shape, const px::PxRigidActor* actor, px::PxHitFlags& queryFlags) override
    {
        bool in_ignore_list{ false };
        void* actor_address = actor->userData;
        if (actor_address != nullptr) {
            for (auto* address : objects_address_to_ignore) {
                if (actor_address == address) {
                    in_ignore_list = true;
                    break;
                }
            }
        }

        if (in_ignore_list) {
            return px::PxQueryHitType::eNONE;
        }
        return px::PxQueryHitType::eBLOCK;
    }
    virtual px::PxQueryHitType::Enum postFilter(const px::PxFilterData& filterData, const px::PxQueryHit& hit, const px::PxShape* shape, const px::PxRigidActor* actor) override
    {
        return px::PxQueryHitType::eBLOCK;
    }
};