#pragma once
#include "DogeDefines.h"
#include "PhysXFramework.h"
#include "Component.h"
#include "ColliderType.h"
#include "Vector3.h"
#include "Color.h"

// Memo
// 1. 얘는 일종의 컨테이너. 실제 PxActor가 업데이트되는 시점은 FixedUpdate 이후

DOGE_NAMESPACE_BEGIN

class Collider : public Component
{
	friend class Object;
	friend class PhysicsManager;

protected:
	ColliderType type;
	Vector3 anchor{ 0, 0, 0 };
	
	bool is_trigger{ false };
	bool need_to_update_shape{ false };

	class PhysicsMaterial* physics_material{ nullptr };
protected:
	px::PxShape* shape{ nullptr };
	uint physics_layer_slot;
public:
	Collider();
	~Collider();

	bool GetIsTrigger() { return is_trigger; }

	Vector3 GetAnchor() { return anchor; }
	void SetAnchor(Vector3 anchor) { this->anchor = anchor; }

	ColliderType GetType() { return type; }
	class PhysicsMaterial* GetPhysicsMaterial() { return physics_material; }

	void SetPhysicsMateiral(class PhysicsMaterial* material);

	virtual void DrawBounds(Color color = Color{ 1,0,0,1 }) {};
	virtual void SetIsTrigger(bool is_trigger) abstract;
	virtual void AttachShapeToActor() abstract;
	virtual void UpdateShape() abstract;
	virtual void DetachShapeToActor() abstract;
	virtual void SetSizeFollowingMesh() abstract;

	void SetPhysicsLayer(uint physics_layer);
};

DOGE_NAMESPACE_END

using Collider = DogeEngine::Collider;