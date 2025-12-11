#pragma once
#include "DogeDefines.h"
#include "Component.h"
#include "PhysXFramework.h"
#include "PhysicsMaterial.h"
#include "Vector3.h"

// Memo
// 1. PxControllerManager는 PxScene당 하나 -> PhysicsScene에서 생성
// 2. PxCapusleController를 추가하면 자기가 알아서 KinematicBody Actor를 추가한다.
//	-> 이러면 PhysicsActor랑 충돌 문제가 발생하는데... 일단 임시로 PhysicsActor가 있으면 기존의 actor를 지우고 컨트롤러의 actor를 집어넣고, PhysicsActor가 없으면 새로 만들어서 넣게 해놨다. 이게 맞는 지는 모르겠다.
// 3. move 함수의 첫 번쨰 인자는 실제 이동 거리, 세 번째 elapsedTime은 내부 충돌 계산을 위해 필요하다.
// 4. Move 함수에서 실제로 move를 호출하지 않고 단지 velocity에 값을 넣은 뒤 Scene의 PhysicsUpdate에서 Velocity를 중력과 함께 계산하도록 했는데, 이는 현재 PhysX 업데이트 로직이 << Object to PxActor 트랜스폼 갱신 -> PhysX 업데이트 -> PxActor to Object 트랜스폼 갱신 >> 순서기 때문에, 바로 move를 사용하면 move를 사용한 뒤 Object to PxActor 트랜스폼 갱신에 의해 동작이 무시되기 때문이다.

DOGE_NAMESPACE_BEGIN

class PlayerController : public Component
{
	PhysicsMaterial* material{ nullptr };
	px::PxCapsuleController* controller{ nullptr };
	px::PxControllerFilters controller_filter{};

	float height{ 1.0f };
	float radius{ 1.0f };
	float density{ 100.0f };
	float contact_offset{ 0.05f };
	float slope_limit{ 0.2f };
	float step_offset{ 0.75f };

	Vector3 gravity{ 0, -9.81f, 0 };
	Vector3 velocity{ 0, 0, 0 };

	bool is_ground{ false };

	float slide_down_slope_maximum_distance{ 0.5f };
	// 경사면을 내려갈 때 레이를 쏴서 maximum_distance 내에 충돌체가 감지되면 해당 위치로 이동하여 경사면에 붙어서 이동하는듯한 효과를 구현합니다.
	// 테스트 용도. 현재는 점프를 할 때나 위에서 떨어지고 착지하기 직전에도 강제로 이동하는 문제가 있기 때문에 실용성은 없습니다.
	bool slide_down_slope{ false };

public:
	~PlayerController();

	void OnFirstAttach() override;
	void OnMultipleAttach() override;
	void SetSize(float height, float radius);
	void UpdateShape();

	void SetPosition(Vector3 position);
	Vector3 GetPosition();

	void Move(Vector3 movement);
	void Jump(float power);
	void AddVelocity(Vector3 velocity);

	bool IsGround() { return is_ground; }


	void CalculateVelocity();
	void ResetMovementVelocity();

	px::PxCapsuleController* GetController() { return controller; }
};

DOGE_NAMESPACE_END

using PlayerController = DogeEngine::PlayerController;