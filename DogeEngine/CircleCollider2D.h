#pragma once
#include "Collider2D.h"
#include "Color.h"

DOGE_NAMESPACE_BEGIN

class CircleCollider2D : public Collider2D
{
	float radius;
public:

	CircleCollider2D();

	void SetSize(float radius);
	// SpriteRenderer의 사이즈를 참고합니다.
	void SetSizeAutomatically();

	float GetRadius();

	virtual void DrawBounds(Color color = Color{ 1, 0, 0, 1 }) override;
};

DOGE_NAMESPACE_END