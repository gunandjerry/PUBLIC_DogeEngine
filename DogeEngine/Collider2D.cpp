#include "Collider2D.h"
#include "CollisionCheck.h"
#include "Vector3.h"
#include "Object.h"
#include "Transform.h"
#include "Camera.h"
#include "InputManager.h"

DOGE_NAMESPACE_BEGIN

bool Collider2D::IsCollideWith(Collider2D* _collider)
{
	// 첫 번째가 밀어내는 방향의 기준이 되는 rbCollider, 두 번째가 다른 콜라이더
	return CollisionCheck::CheckBetweenColliders(this, _collider);
}
bool Collider2D::IsCollideWith(Vector2 point)
{
	return CollisionCheck::CheckBetweenColliderAndPoint(this, point);
}
bool Collider2D::IsCollideWith(Vector2 lineStart, Vector2 lineEnd)
{
	return CollisionCheck::CheckBetweenColliderAndLine(this, lineStart, lineEnd);
}
bool Collider2D::IsCollideWithCursor()
{
	//Vector2 mousePoint = Camera::ScreenToWorldPoint(Input::GetMousePos());
	//return DG::CollisionCheck::CheckBetweenColliderAndPoint(this, mousePoint);
	return false;
}
float Collider2D::GetOverlapAmountBySATWith(Collider2D* _collider, Vector2 moveDir)
{
	return CollisionCheck::GetOverlapAmountBySAT(this, _collider, moveDir);
}
void Collider2D::SetAnchor(float x, float y)

{
	anchor.x = x;
	anchor.y = y;
}
Vector2 Collider2D::GetAnchor()
{
	Vector3 scale = GetOwner()->transform->GetScale();
	return Vector2{ anchor.x * scale.x, anchor.y * scale.y };
}
Vector2 Collider2D::GetCenterPosition()
{
	Vector3 pos = GetOwner()->transform->GetPosition();
	Vector3 _anchor = GetAnchor();
	return (pos + _anchor).ToVector2();
}
Collider2DType Collider2D::GetColliderType()
{
	return type;
}

DOGE_NAMESPACE_END