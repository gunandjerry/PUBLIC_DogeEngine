#include <cmath>
#include "Vector2.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "Math.h"
#include "DogeDefines.h"
#include "DebugManager.h"

//Vector3::Vector3()
//{
//	x = 0, y = 0, z = 0;
//}
//Vector3::Vector3(float a, float b, float c)
//{
//	x = a, y = b, z = c;
//}
//
Vector3::Vector3(const Vector2& vec)
{
	x = vec.x, y = vec.y, z = 0;
}

XMVECTOR Vector3::ToXMVECTOR() const
{
	return XMLoadFloat3(this);
}

XMVECTOR Vector3::ToXMVECOTR_Homogeneous() const
{
	return XMVectorSet(x, y, z, 1.0f);
}

px::PxVec3 Vector3::ToPxVec3() const
{
	return px::PxVec3(x, y, z);
}

Vector3::operator XMVECTOR() const
{
	return XMLoadFloat3(this);
}

Vector3::operator XMFLOAT3() const
{
	return XMFLOAT3(x, y, z);
}

Vector3::operator px::PxVec3() const
{
	return px::PxVec3(x, y, z);
}

Vector3 Vector3::operator-() const
{
	return Vector3{ -x, -y, -z };
}

Vector3 Vector3::operator+(const Vector3& vec) const
{
	//return Vector3{ x + vec.x, y + vec.y, z + vec.z };

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 Vector3::operator+(const Vector2& vec) const
{
	//return Vector3{ x + vec.x, y + vec.y, z };

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
//Vector3 Vector3::operator+(const int val) const
//{
//	//return Vector3{ x + val, y + val, z + val };
//
//}
//Vector3 Vector3::operator+(const float val) const
//{
//	//return Vector3{ x + val, y + val, z + val };
//
//}

Vector3 Vector3::operator-(const Vector3& vec) const
{
	//return Vector3{ x - vec.x, y - vec.y, z - vec.z };

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 Vector3::operator-(const Vector2& vec) const
{
	//return Vector3{ x - vec.x, y - vec.y, z };

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
//Vector3 Vector3::operator-(const int val) const
//{
//	return Vector3{ x - val, y - val, z - val };
//}
//Vector3 Vector3::operator-(const float val) const
//{
//	return Vector3{ x - val, y - val, z - val };
//}

Vector3 Vector3::operator*(const Vector3& vec) const
{
	//return Vector3{ x * vec.x, y * vec.y, z * vec.z };

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator*(const Vector2& vec) const
{
	//return Vector3{ x * vec.x, y * vec.y, z };

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator*(const int mult) const
{
	//return Vector3{ x * mult, y * mult, z * mult };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), (float)mult);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 Vector3::operator*(const float mult) const
{
	//return Vector3{ x * mult, y * mult, z * mult };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator*(const XMMATRIX& matrix) const
{
	XMVECTOR v = XMVector3TransformCoord(ToXMVECTOR(), matrix);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator/(const Vector3& vec) const
{
	//return Vector3();

	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator/(const int divide) const
{
	//return Vector3{ x / divide, y / divide, z / divide };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / (float)divide);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::operator/(const float divide) const
{
	//return Vector3{ x / divide, y / divide, z / divide };

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / (float)divide);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3& Vector3::operator+=(const Vector3& vec)
{
	/*x += vec.x;
	y += vec.y;
	z += vec.z;
	return *this;*/

	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat3(this, v);
	return *this;
}
Vector3& Vector3::operator-=(const Vector3& vec)
{
	/*x -= vec.x;
	y -= vec.y;
	z -= vec.z;
	return *this;*/

	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat3(this, v);
	return *this;
}
Vector3& Vector3::operator*=(const XMMATRIX& matrix)
{
	XMVECTOR v = XMVector3TransformCoord(ToXMVECTOR(), matrix);
	XMStoreFloat3(this, v);
	return *this;
}
Vector3& Vector3::operator*=(const Vector3& vec)
{
	/*x *= vec.x;
	y *= vec.y;
	z *= vec.z;
	return *this;*/

	XMVECTOR v = XMVectorMultiply(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat3(this, v);
	return *this;
}
Vector3& Vector3::operator*=(const float mult)
{
	XMVECTOR v = XMVectorScale(ToXMVECTOR(), mult);
	XMStoreFloat3(this, v);
	return *this;
}
Vector3& Vector3::operator/=(const Vector3& vec)
{
	if (vec.x == 0.0f || vec.y == 0.0f || vec.z == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorDivide(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat3(this, v);
	return *this;
}

Vector3& Vector3::operator/=(const float divide)
{
	if (divide == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR v = XMVectorScale(ToXMVECTOR(), 1.f / divide);
	XMStoreFloat3(this, v);
	return *this;
}

bool Vector3::operator==(const Vector3& vec) const
{
	/*if (x == vec.x && y == vec.y && z == vec.z)
	{
		return true;
	}
	return false;*/

	return XMVector3Equal(ToXMVECTOR(), vec.ToXMVECTOR());
}

bool Vector3::operator!=(const Vector3& vec) const
{
	return XMVector3NotEqual(ToXMVECTOR(), vec.ToXMVECTOR());
}

Vector3 Vector3::CrossProduct(const Vector3& vec) const
{
	/*float n_x = y * vec.z - z * vec.y;
	float n_y = z * vec.x - x * vec.z;
	float n_z = x * vec.y - y * vec.x;

	return Vector3{ n_x, n_y, n_z };*/

	XMVECTOR v = XMVector3Cross(ToXMVECTOR(), vec.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
float Vector3::DotProduct(const Vector3& vec) const
{
	//return (x * vec.x) + (y * vec.y) + (z * vec.z);

	XMVECTOR v = XMVector3Dot(ToXMVECTOR(), vec.ToXMVECTOR());
	return XMVectorGetX(v);
}

float Vector3::DotProduct(const Vector3& v1, const Vector3& v2)
{
	return v1.DotProduct(v2);
}

Vector3 Vector3::Reflect(const Vector3& normal) const
{
	/*Vector3 project = normal * Vector3{ -x, -y, -z }.DotProduct(normal);
	Vector3 reflect = Vector3{ x, y, z } + (2 * project);
	return reflect;*/

	XMVECTOR v = XMVector3Reflect(ToXMVECTOR(), normal.ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

float Vector3::DistanceTo(const Vector3& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector3Length(v);
	return XMVectorGetX(l);
}

float Vector3::DistanceToSquare(const Vector3& vec) const
{
	XMVECTOR v = XMVectorSubtract(vec.ToXMVECTOR(), ToXMVECTOR());
	XMVECTOR l = XMVector3LengthSq(v);
	return XMVectorGetX(l);
}

float Vector3::Magnitude() const
{
	//return sqrt((x * x) + (y * y) + (z * z));
	//return Math::GetSqrtFast((x * x) + (y * y) + (z * z));

	XMVECTOR v = XMVector3Length(ToXMVECTOR());
	return XMVectorGetX(v);
}

float Vector3::MagnitudeSquare() const
{
	//return (x * x) + (y * y) + (z * z);

	XMVECTOR v = XMVector3LengthSq(ToXMVECTOR());
	return XMVectorGetX(v);
}


Vector3::Vector3(const px::PxVec3& pxVec)
{
	x = pxVec.x;
	y = pxVec.y;
	z = pxVec.z;
}

Vector2 Vector3::ToVector2() const
{
	return Vector2{ x, y };
}

Vector3 Vector3::Normalize() const
{
	//float magnitude = Magnitude();
	//// 변수가 분모로 올 때는 항상 0으로 나누지 못 하도록 주의하자.
	//if (Math::Approximate(magnitude, 0.0f))
	//{
	//	return Vector3{ 0, 0, 0 };
	//}
	//return Vector3(x / magnitude, y / magnitude, z / magnitude);

	XMVECTOR v = XMVector3Normalize(ToXMVECTOR());
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

void Vector3::Clamp(const Vector3& min, const Vector3& max)
{
	XMVECTOR x = XMVectorClamp(ToXMVECTOR(), min.ToXMVECTOR(), max.ToXMVECTOR());
	XMStoreFloat3(this, x);
}

Vector3 Vector3::Right()
{
	return Vector3(1, 0, 0);
}

Vector3 Vector3::Up()
{
	return Vector3(0, 1, 0);
}

Vector3 Vector3::Down()
{
	return Vector3(0, -1, 0);
}

Vector3 Vector3::Left()
{
	return Vector3(-1, 0, 0);
}

Vector3 Vector3::Forward()
{
	return Vector3(0, 0, 1);
}

Vector3 Vector3::Back()
{
	return Vector3(0, 0, -1);
}

Vector3 Vector3::One()
{
	return Vector3(1, 1, 1);
}

Vector3 Vector3::Zero()
{
	return Vector3(0, 0, 0);
}

Vector3 Vector3::Min()
{
	return Vector3(-FLT_MAX, -FLT_MAX, -FLT_MAX);
}

Vector3 Vector3::Max()
{
	return Vector3(FLT_MAX, FLT_MAX, FLT_MAX);
}

void Vector3::AddToAllElement(float amount)
{
	x += amount;
	y += amount;
	z += amount;
}

Vector3 Vector3::Rotate(const Quaternion& quat) const
{
	//// D2DMatrix::Rotation이 시계방향으로 회전하므로 여기서도 시계방향으로 회전
	//// 반시계는 cosX - sinX, sinX + cosX
	//// 시계는 cosX + sinX, -sinX + cosX
	//float cosX = cos(radian);
	//float sinX = sin(radian);
	//return Vector3(x * cosX + y * sinX, x * -sinX + y * cosX, 0);

	XMVECTOR q = XMLoadFloat4(&quat);
	XMVECTOR v = XMVector3Rotate(ToXMVECTOR(), q);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 Vector3::RotateAt(Vector3 anchor, const Quaternion& quat) const
{
	/*Vector3 pos = Vector3{ x, y, z } - anchor;
	pos = pos.Rotate(radian);
	return pos + anchor;*/

	Vector3 newVector = Vector3{ x - anchor.x, y - anchor.y, z - anchor.z };
	XMVECTOR q = XMLoadFloat4(&quat);
	XMVECTOR v = XMVector3Rotate(newVector.ToXMVECTOR(), q);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 Vector3::Reverse() const
{
	return Vector3(-x, -y, -z);
}

Vector3 Vector3::Lerp(Vector3 start, Vector3 end, float t)
{
	/*Vector3 vec = end - start;
	return start + (vec * p);*/

	XMVECTOR v = XMVectorLerp(start.ToXMVECTOR(), end.ToXMVECTOR(), t);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 Vector3::SmoothDamp(Vector3 current, Vector3 target, Vector3& currentVelocity, float smoothTime, float maxSpeed)
{
	// SIMD를 사용하지 못 하므로 알잘딱으로 사용
	float x = Math::SmoothDamp(current.x, target.x, currentVelocity.x, smoothTime, maxSpeed);
	float y = Math::SmoothDamp(current.y, target.y, currentVelocity.y, smoothTime, maxSpeed);
	float z = Math::SmoothDamp(current.z, target.z, currentVelocity.z, smoothTime, maxSpeed);

	return Vector3{ x, y, z };
}

void Vector3::ReplaceWithBiggerScalar(Vector3 other)
{
	if (other.x > this->x) this->x = other.x;
	if (other.y > this->y) this->y = other.y;
	if (other.z > this->z) this->z = other.z;
}

void Vector3::ReplaceWithSmallerScalar(Vector3 other)
{
	if (other.x < this->x) this->x = other.x;
	if (other.y < this->y) this->y = other.y;
	if (other.z < this->z) this->z = other.z;
}


//Vector3 operator+(const int val, Vector3 v)
//{
//	return v + val;
//}
//
//Vector3 operator+(const float val, Vector3 v)
//{
//	return v + val;
//}
//
//Vector3 operator-(const int val, Vector3 v)
//{
//	return v - val;
//}
//
//Vector3 operator-(const float val, Vector3 v)
//{
//	return v - val;
//}

Vector3 operator*(const int mult, Vector3 vec)
{
	//return v * mult;

	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), (float)mult);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
Vector3 operator*(const float mult, Vector3 vec)
{
	//return v * mult;

	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), mult);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}

Vector3 operator*(const XMMATRIX& matrix, Vector3 vec)
{
	XMVECTOR v = XMVector3TransformCoord(vec.ToXMVECTOR(), matrix);
	Vector3 r;
	XMStoreFloat3(&r, v);
	return r;
}
