#include "CircleCollider2D.h"
#include "Object.h"
#include "SpriteRenderer.h"
#include "Vector3.h"
#include "DrawingManager.h"

DOGE_NAMESPACE_BEGIN

CircleCollider2D::CircleCollider2D() : radius(50)
{
}
void CircleCollider2D::SetSize(float _radius)
{
	radius = _radius;
}
void CircleCollider2D::SetSizeAutomatically()
{
	/*SpriteRenderer* renderer = GetOwner()->GetComponent<SpriteRenderer>();
	if (renderer != nullptr)
	{
		radius = renderer->GetWidth() >= renderer->GetHeight() ? renderer->GetWidth() / 2 : renderer->GetHeight() / 2;
	}*/
}
float CircleCollider2D::GetRadius()
{
	Vector3 scale = GetOwner()->transform->GetScale();
	return radius * scale.x;
}
void CircleCollider2D::DrawBounds(Color color)
{
	//DrawingManager::DrawCircle(GetCenterPosition(), GetRadius(), Color{ 1,0,0,1 }, 1.0f);
}

DOGE_NAMESPACE_END