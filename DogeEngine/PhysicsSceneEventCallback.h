#pragma once
#include "PhysXFramework.h"
#include "DogeDefines.h"
#include "CollisionInfo.h"

// Memo
// 1. PxContactPairHeader -> 충돌한 두 액터 정보
//  PxContactPair -> 두 액터의 충돌 정보 배열. 예컨대 복잡한 메쉬를 가진 두 액터는 여러 지점에서 충돌할 수 있음.

DOGE_NAMESPACE_BEGIN

class PhysicsSceneEventCallback : public px::PxSimulationEventCallback
{
public:
    void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 pairCount) override;

    void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override;

    void onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count) override {}

    void onWake(physx::PxActor** actors, physx::PxU32 count) override {}

    void onSleep(physx::PxActor** actors, physx::PxU32 count) override {}

    void onAdvance(const physx::PxRigidBody* const* bodyBuffer, const physx::PxTransform* poseBuffer, const physx::PxU32 count) override {}
};

DOGE_NAMESPACE_END