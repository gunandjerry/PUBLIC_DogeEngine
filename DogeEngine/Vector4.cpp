#include <cmath>
#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"
#include "Quaternion.h"
#include "Math.h"
#include "DogeDefines.h"
#include "DebugManager.h"

XMFLOAT4 Vector4::ToXMFLOAT4() const
{
	return (XMFLOAT4)*this;
}

XMVECTOR Vector4::ToXMVECTOR() const
{
	return XMLoadFloat4(this);
}

Vector4::operator XMVECTOR() const
{
	return XMLoadFloat4(this);
}

Vector4 Vector4::operator-() const
{
	return Vector4{ -x, -y, -z, -w };
}

Vector4 Vector4::operator+(const Vector4& vec) const
{
	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator-(const Vector4& vec) const
{
	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator*(const Vector4& vec) const
{
	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator*(const int mult) const
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), (float)mult);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator*(const float mult) const
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator/(const Vector4& vec) const
{
	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator/(const int divide) const
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / (float)divide);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 Vector4::operator/(const float divide) const
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / divide);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4& Vector4::operator+=(const Vector4& vec)
{
	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Vector4& Vector4::operator-=(const Vector4& vec)
{
	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Vector4& Vector4::operator*=(const Vector4& vec)
{
	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Vector4& Vector4::operator*=(const float mult)
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	XMStoreFloat4(this, v);
	return *this;
}

Vector4& Vector4::operator/=(const Vector4& vec)
{
	if (vec.x == 0.0f || vec.y == 0.0f || vec.z == 0.0f || vec.w == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Vector4& Vector4::operator/=(const float divide)
{
	if (divide == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / divide);
	XMStoreFloat4(this, v);
	return *this;
}

bool Vector4::operator==(const Vector4& vec) const
{
	return XMVector4Equal(ToXMVECTOR(), vec.ToXMVECTOR());
}

bool Vector4::operator!=(const Vector4& vec) const
{
	return XMVector4NotEqual(ToXMVECTOR(), vec.ToXMVECTOR());
}

Vector4 Vector4::CrossProduct(const Vector4& vec1, const Vector4& vec2) const
{
	XMVECTOR v = XMVector4Cross(ToXMVECTOR(), vec1.ToXMVECTOR(), vec2.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

float Vector4::DotProduct(const Vector4& vec) const
{
	XMVECTOR v = XMVector4Dot(ToXMVECTOR(), vec.ToXMVECTOR());
	return XMVectorGetX(v);
}

Vector4 Vector4::Reflect(const Vector4& normal) const
{
	XMVECTOR v = XMVector4Reflect(ToXMVECTOR(), normal.ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

float Vector4::DistanceTo(const Vector4& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector4Length(v);
	return XMVectorGetX(l);
}

float Vector4::DistanceToSquare(const Vector4& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector4LengthSq(v);
	return XMVectorGetX(l);
}

float Vector4::Magnitude() const
{
	XMVECTOR v = XMVector4Length(ToXMVECTOR());
	return XMVectorGetX(v);
}

float Vector4::MagnitudeSquare() const
{
	XMVECTOR v = XMVector4LengthSq(ToXMVECTOR());
	return XMVectorGetX(v);
}

Vector2 Vector4::ToVector2() const
{
	return Vector2{ x, y };
}

Vector3 Vector4::ToVector3() const
{
	return Vector3{ x, y, z };
}

Vector4 Vector4::Normalize() const
{
	XMVECTOR v = XMVector4Normalize(ToXMVECTOR());
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

void Vector4::Clamp(const Vector4& min, const Vector4& max)
{
	XMVECTOR x = XMVectorClamp(ToXMVECTOR(), min.ToXMVECTOR(), max.ToXMVECTOR());
	XMStoreFloat4(this, x);
}

Vector4 Vector4::One()
{
	return Vector4{ 1, 1, 1, 1 };
}

Vector4 Vector4::Zero()
{
	return Vector4{ 0, 0, 0, 0 };
}

void Vector4::AddToAllElement(float amount)
{
	x += amount;
	y += amount;
	z += amount;
	w += amount;
}

Vector4 Vector4::Reverse() const
{
	return Vector4{ -x, -y, -z, -w };
}

Vector4 Vector4::Lerp(Vector4 start, Vector4 end, float t)
{
	XMVECTOR v = XMVectorLerp(start.ToXMVECTOR(), end.ToXMVECTOR(), t);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 operator*(const int mult, Vector4 vec)
{
	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), (float)mult);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}

Vector4 operator*(const float mult, Vector4 vec)
{
	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), mult);
	Vector4 r;
	XMStoreFloat4(&r, v);
	return r;
}
