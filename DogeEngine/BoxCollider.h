#pragma once
#include "DogeDefines.h"
#include "Collider.h"
#include "Size.h"
#include "Color.h"

// Memo
// 1. 지금은 컴포넌트 추가할 때 생성하는 쪽에서 메쉬 aabb 체크해서 사이즈를 초기화하고 있는데, 그 방법밖에 없나?
// 2. shape attach는 Object::AfterAddCollider에서 수행

// Todo
// 1. 메쉬가 없는 오브젝트에 추가할 경우 자식에 메쉬가 있는지 순회하며 체크, 모든 자식들을 아우를 수 있는 바운딩 박스를 부착할 것. 자식들의 바운딩 박스를 합칠 때 부모의 scale을 곱해야 함을 잊지 말자.
//	-> 지금은 그냥 기본 사이즈에 scale을 곱하다보니, 메쉬 자식들을 들고 있는 부모의 scale이 크면 콜라이더도 크게 생성되는 문제가 있다.

DOGE_NAMESPACE_BEGIN

class BoxCollider : public Collider
{
	float width{ 1.0f };
	float height{ 1.0f };
	float depth{ 1.0f };

public:
	BoxCollider() {}
	~BoxCollider();
	
	void SetSize(float width, float height, float depth);
	virtual void SetSizeFollowingMesh() override; // 초기화용 / 메쉬 없는 애들은 그냥 기본 사이즈로 UpdateShape 호출해야 함.
	virtual void DrawBounds(Color color = { 1, 0, 0, 1 }) override;

	virtual void AttachShapeToActor() override;
	virtual void UpdateShape() override;
	virtual void DetachShapeToActor() override;

	virtual void SetIsTrigger(bool is_trigger) override;
};

DOGE_NAMESPACE_END

using BoxCollider = DogeEngine::BoxCollider;