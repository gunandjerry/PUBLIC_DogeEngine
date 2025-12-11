#pragma once
#include "DogeDefines.h"
#include "Collider.h"

// Memo
// 1. shape attach는 Object::AfterAddCollider에서 수행

DOGE_NAMESPACE_BEGIN

class SphereCollider : public Collider
{
	float radius{ 0.5f };
public:
	SphereCollider() {}
	~SphereCollider();

	float GetRadius() { return radius; }
	void SetSize(float radius);
	virtual void SetSizeFollowingMesh() override; // 초기화용 / 메쉬 없는 애들은 그냥 기본 사이즈로 UpdateShape 호출해야 함.
	virtual void DrawBounds(Color color = Color{ 1, 0, 0, 1 }) override;

	virtual void AttachShapeToActor() override;
	virtual void UpdateShape() override;
	virtual void DetachShapeToActor() override;

	virtual void SetIsTrigger(bool is_trigger) override;
};

DOGE_NAMESPACE_END

using SphereCollider = DogeEngine::SphereCollider;