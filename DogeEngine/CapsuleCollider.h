#pragma once
#include "DogeDefines.h"
#include "Collider.h"

// Memo
// 1. shape attach는 Object::AfterAddCollider에서 수행

DOGE_NAMESPACE_BEGIN

class CapsuleCollider : public Collider
{
	float body_height{ 1.0f }; // half_height 아님!
	float radius{ 1.0f };
public:
	CapsuleCollider() {}
	~CapsuleCollider();

	void SetSize(float body_height, float radius);
	virtual void SetSizeFollowingMesh() override; // 초기화용 / 메쉬 없는 애들은 그냥 기본 사이즈로 UpdateShape 호출해야 함.
	virtual void DrawBounds(Color color = { 1, 0, 0, 1 }) override;

	virtual void AttachShapeToActor() override;
	virtual void UpdateShape() override;
	virtual void DetachShapeToActor() override;

	virtual void SetIsTrigger(bool is_trigger) override;


	float GetBodyHeight() { return body_height; }
	float GetRadius() { return radius; }
};

DOGE_NAMESPACE_END

using CapsuleCollider = DogeEngine::CapsuleCollider;