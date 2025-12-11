#include "Rigidbody2D.h"
#include "Object.h"
#include "TimeManager.h"

DOGE_NAMESPACE_BEGIN

void Rigidbody2D::MoveObject()
{
	GetOwner()->transform->Translate(velocity * Time::GetFixedDeltaTime());
}
void Rigidbody2D::MoveBackObject()
{
	GetOwner()->transform->Translate(-velocity * Time::GetFixedDeltaTime());
}
void Rigidbody2D::AddForce(Vector3 force, ForceMode2D mode)
{
	if (mode == ForceMode2D::Force)
	{
		velocity = velocity + force / mass * Time::GetFixedDeltaTime();
	}
	else if (mode == ForceMode2D::Impulse)
	{
		velocity = velocity + force / mass;
	}
}

DOGE_NAMESPACE_END