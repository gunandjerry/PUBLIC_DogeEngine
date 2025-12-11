#include <cmath>
#include "Vector2.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "Math.h"
#include "DogeDefines.h"
#include "DebugManager.h"

//Vector2::Vector2()
//{
//	x = 0, y = 0;
//}
//Vector2::Vector2(float a, float b)
//{
//	x = a, y = b;
//}
//
Vector2::Vector2(const Vector3& vec)
{
	x = vec.x, y = vec.y;
}

XMFLOAT2 Vector2::ToXMFLOAT2() const
{
	return (XMFLOAT2)*this;
}

XMVECTOR Vector2::ToXMVECTOR() const
{
	return XMLoadFloat2(this);
}

Vector2::operator XMVECTOR() const noexcept
{
	return XMLoadFloat2(this);
}

Vector2 Vector2::operator-()
{
	return Vector2{ -x, -y };
}

Vector2 Vector2::operator+(const Vector2& vec) const
{
	//return Vector2{ x + vec.x, y + vec.y };

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector3 Vector2::operator+(const Vector3& vec) const
{
	//return Vector3{ x + vec.x, y + vec.y, vec.z };

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
//Vector2 Vector2::operator+(const int val) const
//{
//	//return Vector2{ x + val, y + val };
//
//	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), Vector2{val, val}.ToXMVECTOR());
//	Vector2 r;
//	XMStoreFloat2(&r, v);
//	return r;
//}
//Vector2 Vector2::operator+(const float val) const
//{
//	//return Vector2{ x + val, y + val };
//
//	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), Vector2{ val, val }.ToXMVECTOR());
//	Vector2 r;
//	XMStoreFloat2(&r, v);
//	return r;
//}
Vector2 Vector2::operator-(const Vector2& vec) const
{
	//return Vector2{ x - vec.x, y - vec.y };

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector3 Vector2::operator-(const Vector3& vec) const
{
	//return Vector3{ x - vec.x, y - vec.y, vec.z };

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
//Vector2 Vector2::operator-(const int val) const
//{
//	//return Vector2{ x - val, y - val };
//
//	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), Vector2{ val, val }.ToXMVECTOR());
//	Vector2 r;
//	XMStoreFloat2(&r, v);
//	return r;
//}
//Vector2 Vector2::operator-(const float val) const
//{
//	//return Vector2{ x - val, y - val };
//
//	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), Vector2{ val, val }.ToXMVECTOR());
//	Vector2 r;
//	XMStoreFloat2(&r, v);
//	return r;
//}
Vector2 Vector2::operator*(const Vector2& vec) const
{
	//return Vector2{ x * vec.x, y * vec.y };

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector3 Vector2::operator*(const Vector3& vec) const
{
	//return Vector2{ x * vec.x, y * vec.y };

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector2 Vector2::operator*(const int mult) const
{
	//return Vector2{ x * mult, y * mult };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), (float)mult);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2 Vector2::operator*(const float mult) const
{
	//return Vector2{ x * mult, y * mult };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2 Vector2::operator/(const Vector2& vec) const
{
	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2 Vector2::operator/(const int divide) const
{
	//return Vector2{ x / divide, y / divide };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / (float)divide);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2 Vector2::operator/(const float divide) const
{
	//return Vector2{ x / divide, y / divide };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / (float)divide);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2& Vector2::operator+=(const Vector2& vec)
{
	/*x += vec.x;
	y += vec.y;
	return *this;*/

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat2(this, v);
	return *this;
}
Vector2& Vector2::operator-=(const Vector2& vec)
{
	/*x -= vec.x;
	y -= vec.y;
	return *this;*/

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat2(this, v);
	return *this;
}
Vector2& Vector2::operator*=(const Vector2& vec)
{
	/*x *= vec.x;
	y *= vec.y;
	return *this;*/

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat2(this, v);
	return *this;
}
Vector2& Vector2::operator*=(const float mult)
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	XMStoreFloat2(this, v);
	return *this;
}
Vector2& Vector2::operator/=(const Vector2& vec)
{
	if (vec.x == 0.0f || vec.y == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat2(this, v);
	return *this;
}
Vector2& Vector2::operator/=(const float divide)
{
	if (divide == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / divide);
	XMStoreFloat2(this, v);
	return *this;
}
bool Vector2::operator==(const Vector2& vec) const
{
	/*if (x == vec.x && y == vec.y)
	{
		return true;
	}
	return false;*/

	return XMVector2Equal(ToXMVECTOR(), vec.ToXMVECTOR());
}
bool Vector2::operator!=(const Vector2& vec) const
{
	//return !operator==(vec);

	return XMVector2NotEqual(ToXMVECTOR(), vec.ToXMVECTOR());
}
float Vector2::DotProduct(const Vector2& vec) const
{
	//return (x * vec.x) + (y * vec.y);

	XMVECTOR v = XMVector2Dot(ToXMVECTOR(), vec.ToXMVECTOR());
	return XMVectorGetX(v);
}
Vector2 Vector2::Reflect(const Vector2& normal) const
{
	/*Vector2 project = normal * Vector2{ -x, -y }.DotProduct(normal);
	Vector2 reflect = Vector2{ x, y } + (2 * project);
	return reflect;*/

	XMVECTOR v = XMVector2Reflect(ToXMVECTOR(), normal.ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
float Vector2::DistanceTo(const Vector2& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector2Length(v);
	return XMVectorGetX(l);
}
float Vector2::DistanceToSquare(const Vector2& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector2LengthSq(v);
	return XMVectorGetX(l);
}
float Vector2::Magnitude() const
{
	//return sqrt((x * x) + (y * y));
	//return Math::GetSqrtFast((x * x) + (y * y));

	XMVECTOR v = XMVector2Length(ToXMVECTOR());
	return XMVectorGetX(v);
}

float Vector2::MagnitudeSquare() const
{
	//return (x * x) + (y * y);

	XMVECTOR v = XMVector2LengthSq(ToXMVECTOR());
	return XMVectorGetX(v);
}

Vector3 Vector2::ToVector3() const
{
	return Vector3{ x, y, 0 };
}

Vector2 Vector2::Normalize() const
{
	//float magnitude = Magnitude();
	//// 변수가 분모로 올 때는 항상 0으로 나누지 못 하도록 주의하자.
	//if (Math::Approximate(magnitude, 0.0f))
	//{
	//	return Vector2{ 0, 0 };
	//}
	//return Vector2(x / magnitude, y / magnitude);

	XMVECTOR v = XMVector2Normalize(ToXMVECTOR());
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}

void Vector2::Clamp(const Vector2& min, const Vector2& max)
{
	XMVECTOR x = XMVectorClamp(ToXMVECTOR(), min.ToXMVECTOR(), max.ToXMVECTOR());
	XMStoreFloat2(this, x);
}

Vector2 Vector2::Right()
{
	return Vector2(1, 0);
}

Vector2 Vector2::Up()
{
	return Vector2(0, 1);
}

Vector2 Vector2::Down()
{
	return Vector2(0, -1);
}

Vector2 Vector2::Left()
{
	return Vector2(-1, 0);
}
Vector2 Vector2::One()
{
	return Vector2(1, 1);
}
Vector2 Vector2::Zero()
{
	return Vector2(0, 0);
}

void Vector2::AddToAllElement(float amount)
{
	x += amount;
	y += amount;
}

Vector2 Vector2::Rotate(const Quaternion& quat) const
{
	//// D2DMatrix::Rotation이 시계방향으로 회전하므로 여기서도 시계방향으로 회전
	//// 반시계는 cosX - sinX, sinX + cosX
	//// 시계는 cosX + sinX, -sinX + cosX
	//float cosX = cos(radian);
	//float sinX = sin(radian);
	//return Vector2(x * cosX + y * sinX, x * -sinX + y * cosX);
	
	XMVECTOR q = XMLoadFloat4(&quat);
	XMVECTOR v = XMVector3Rotate(ToXMVECTOR(), q);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}

Vector2 Vector2::RotateAt(Vector2 anchor, const Quaternion& quat) const
{
	// 회전을 원점(0, 0)이 아닌 anchor를 기준으로 수행
	/*Vector2 pos = Vector2{ x, y } - anchor;
	pos = pos.Rotate(radian);
	return pos + anchor;*/

	Vector2 newVector = Vector2{ x - anchor.x, y - anchor.y };
	XMVECTOR q = XMLoadFloat4(&quat);
	XMVECTOR v = XMVector3Rotate(newVector.ToXMVECTOR(), q);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}

Vector2 Vector2::Reverse() const
{
	return Vector2(-x, -y);
}

Vector2 Vector2::Lerp(Vector2 start, Vector2 end, float t)
{
	/*Vector2 vec = end - start;
	return start + (vec * p);*/

	XMVECTOR v = XMVectorLerp(start.ToXMVECTOR(), end.ToXMVECTOR(), t);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}

Vector2 Vector2::SmoothDamp(Vector2 current, Vector2 target, Vector2& currentVelocity, float smoothTime, float maxSpeed)
{
	// SIMD를 사용하지 못 하므로 알잘딱으로 사용
	float x = Math::SmoothDamp(current.x, target.x, currentVelocity.x, smoothTime, maxSpeed);
	float y = Math::SmoothDamp(current.y, target.y, currentVelocity.y, smoothTime, maxSpeed);

	return Vector2{ x, y };
}

//Vector2 operator+(const int val, Vector2 v)
//{
//	return v + val;
//}
//
//Vector2 operator+(const float val, Vector2 v)
//{
//	return v + val;
//}
//
//Vector2 operator-(const int val, Vector2 v)
//{
//	return v - val;
//}
//
//Vector2 operator-(const float val, Vector2 v)
//{
//	return v - val;
//}

Vector2 operator*(const int mult, Vector2 vec)
{
	//return v * mult;

	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), (float)mult);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}
Vector2 operator*(const float mult, Vector2 vec)
{
	//return v * mult;

	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), mult);
	Vector2 r;
	XMStoreFloat2(&r, v);
	return r;
}