#pragma once
#include "DogeDefines.h"
#include "Component.h"
#include "CollisionDetectionMode.h"
#include "ForceMode.h"
#include "Vector3.h"

// Memo
// 1. PxRigid 객체를 어떻게 다룰까 생각해봤는데 씬 초기화할 때 오브젝트 순회하면서 구성하는 건 효율은 좋아보이지만 어차피 플레이 중에 생성되는 오브젝트는 그 때 그 때
//    처리해줘야 하니까 중복 코드가 발생할 듯. 그냥 Rigidbody랑 Collider류 추가할 때 PhysicsManager 호출해서 처리해주는 걸로 하겠음.
// 2. 아니면 PhysicsManager에 '물리 설정이 변경된 오브젝트' 저장하는 큐 만들고 게임 루프 최상단에서 순회하면서 처리해주던가 <- 이게 나아보인다?

DOGE_NAMESPACE_BEGIN

class Rigidbody : public Component
{
	float mass{ 1.0f };
	float drag{ 0.0f };
	float angular_drag{ 0.05f };

	bool automatic_center_of_mass{ true };
	bool automatic_tensor{ true };

	bool use_gravity{ true };
	bool is_kinematic{ false };

	CollisionDetectionMode collision_detection_mode{ CollisionDetectionMode::Discrete };

public:
	void SetMass(float mass);
	void SetDrag(float drag);
	void SetAngularDrag(float angular_drag);

	// 이 둘은 PhysX가 알아서 해주는 거 같은데. 굳이 건들지 말자.
	/*void SetAutomaticCenterOfMass(bool automatic_center_of_mass);
	void SetAutomaticTensor(bool automatic_tensor);*/

	void SetUseGravity(bool use_gravity);
	void SetIsKinematic(bool is_kinematic);
	void SetCollisionDetectionMode(CollisionDetectionMode collision_detection_mode);


public:
	void AddForce(Vector3 force, ForceMode force_mode);
	void AddTorque(Vector3 force, ForceMode force_mode);

	void SetVelocity(Vector3 velocity);
	void SetAngularVelocity(Vector3 velocity);

	void SetSleepThreshold(float threshold);



public:
	virtual void OnMultipleAttach() override;
};

DOGE_NAMESPACE_END

using Rigidbody = DogeEngine::Rigidbody;