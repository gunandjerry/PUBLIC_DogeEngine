#pragma once
#include "DogeDefines.h"
#include "PhysXFramework.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "CollisionDetectionMode.h"
#include "ForceMode.h"


// Memo
// 1. PxRigidBody 생성 시점에서 고정되는 것
//	1.1. StaticBody의 경우 -> 모양(AttachShape가 되긴 하는데, 그냥 만들 때 바로 Geometry 전달하는 식으로 쓰는 듯), 마터리얼
//	1.2. DynamicBody의 경우 -> 쉐이프(모양)과 쉐이프를 만들 때 들어가는 마터리얼
// 2. 고정되지 않고 변경 가능한 것
//	각종 플래그, 속도, 각속도, 최고속도, 질량, 항력(Linear/Angular Damping, 유니티의 Drag) 등
// 3. 아직 구조 파악이 끝나지 않아 어떤 변수가 생길 지 모르므로 일단 PhysicsActor가 모든 동작을 관리하고 Rigidbody, Collider의 접근만 허용하는 방식으로 설계할 것.

// Memo:: PhysicsActor 동작 방식 <2025-01-03>
// 1. 리지드 바디를 추가하는 경우
//	1.1. actor에 이미 rigidStatic이 존재 -> 삭제하고 rigidDynamic으로 교체 -> 콜라이더 전부 가져와서 shape attach
//	1.2. actor가 비어있음 -> rigidDynamic 추가 (콜라이더가 없다는 뜻)
// 2. 콜라이더를 추가하는 경우
//	2.1. 리지드 바디가 존재함 -> shape attach
//	2.2. 리지드 바디가 존재하지 않고, actor에 rigidStatic이 존재 -> shape attach
//	2.3. 리지드 바디가 존재하지 않고, actor가 비어있음 -> rigidStatic actor 추가

DOGE_NAMESPACE_BEGIN

enum class PhysicsActorType
{
	DynamicBody,
	KinematicBody,
	StaticBody
};

class PhysicsActor
{
	px::PxRigidActor* actor{ nullptr };
	class PlayerController* connected_controller{ nullptr };

	PhysicsActorType actor_type{};

	// 플래그의 관리 등은 RigidBody, Collider 컴포넌트를 통해 수행.
	// 여기 있는 건 디버그용.
	bool freeze_move_x{ false };
	bool freeze_move_y{ false };
	bool freeze_move_z{ false };
	bool freeze_rotate_x{ false };
	bool freeze_rotate_y{ false };
	bool freeze_rotate_z{ false };

	bool use_gravity{ true };
	bool send_event_on_sleep_and_wake{ false };
	bool enable_simulation{ true };

	bool is_kinematic{ false };

	bool automatic_center_of_mass{ true };
	bool automatic_tensor{ true };

	float mass{ 1.0f };
	float drag{ 0.0f };
	float angular_drag{ 0.05f };

	float sleep_threshold{ 1.0f };

	CollisionDetectionMode collision_detection_mode{ CollisionDetectionMode::Discrete };

public:
	PhysicsActor(class Object* bind_object, Vector3 init_pos, Quaternion init_rot, PhysicsActorType actor_type);
	PhysicsActor(class PlayerController* controller); // 컨트롤러에 의해 생성될 때
	~PhysicsActor();

	px::PxRigidActor* GetActor() { return actor; }
	PhysicsActorType GetActorType() { return actor_type; }

	void SetFreezeMoveX(bool freeze);
	void SetFreezeMoveY(bool freeze);
	void SetFreezeMoveZ(bool freeze);
	void SetFreezeRotateX(bool freeze);
	void SetFreezeRotateY(bool freeze);
	void SetFreezeRotateZ(bool freeze);

	void SetUseGravity(bool use_gravity);
	void SetSendEventOnSleepAndWake(bool send_event);
	void SetEnableSimulation(bool enable_simulation);

	void SetIsKinematic(bool is_kinematic);
	void SetMass(float mass);
	void SetDrag(float drag);
	void SetAngularDrag(float angular_drag);

	// 이 둘은 PhysX가 알아서 해주는 거 같은데. 굳이 건들지 말자.
	//void SetAutomaticCenterOfMass(bool automatic_center_of_mass);
	//void SetAutomaticTensor(bool automatic_tensor);

	void SetCollisionDetectionMode(CollisionDetectionMode detection_mode);



public:
	void AddForce(Vector3 force, ForceMode force_mode);
	void AddTorque(Vector3 force, ForceMode force_mode);

	void SetVelocity(Vector3 velocity);
	void SetAngularVelocity(Vector3 velocity);



public:
	void SetSleepThreshold(float threshold);


public:
	void ConnectWithPlayerController(class PlayerController* controller);


public:
	void UpdateTransformToPxScene(class Transform* transform);
	void UpdateTransformToScene(class Transform* transform);
};

DOGE_NAMESPACE_END