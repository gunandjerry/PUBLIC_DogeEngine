#include "Quaternion.h"
#include "Vector3.h"
#include "Vector4.h"
#include "DogeDefines.h"
#include "Math.h"
#include "DebugManager.h"

Quaternion::Quaternion(const Vector3& vec, float scalar) noexcept
{
	x = vec.x;
	y = vec.y;
	z = vec.z;
	w = scalar;
}

Quaternion::Quaternion(const Vector4& vec) noexcept
{
	x = vec.x;
	y = vec.y;
	z = vec.z;
	w = vec.w;
}
Quaternion& Quaternion::operator=(XMFLOAT4 vec)
{
	x = vec.x;
	y = vec.y;
	z = vec.z;
	w = vec.w;

	return *this;
}
Quaternion Quaternion::Identity()
{
	return Quaternion(0, 0, 0, 1);
}
XMFLOAT4 Quaternion::ToXMFLOAT4() const
{
	return (XMFLOAT4)*this;
}
XMVECTOR Quaternion::ToXMVECTOR() const
{
	return XMLoadFloat4(this);
}
Quaternion::operator XMVECTOR() const noexcept
{
	return XMLoadFloat4(this);
}
px::PxQuat Quaternion::ToPxQuat() const
{
	return px::PxQuat(x, y, z, w);
}
Quaternion Quaternion::operator-() const
{
	Quaternion r;
	XMStoreFloat4(&r, XMVectorNegate(ToXMVECTOR()));

	return r;
}

Quaternion Quaternion::operator+(const Quaternion& vec) const
{
	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	Quaternion r;
	XMStoreFloat4(&r, v);
	return r;
}

Quaternion Quaternion::operator-(const Quaternion& vec) const
{
	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	Quaternion r;
	XMStoreFloat4(&r, v);
	return r;
}

Quaternion Quaternion::operator*(const Quaternion& vec) const
{
	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMVECTOR r = XMQuaternionMultiply(vec.ToXMVECTOR(), ToXMVECTOR());
	Quaternion q;
	XMStoreFloat4(&q, r);
	return q;
}

Quaternion Quaternion::operator*(const int mult) const
{
	float f = (float)mult;
	XMVECTOR v = XMVectorSet(f, f, f, f);

	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMVECTOR r = XMQuaternionMultiply(v, ToXMVECTOR());
	Quaternion q;
	XMStoreFloat4(&q, r);
	return q;
}

Quaternion Quaternion::operator*(const float mult) const
{
	Quaternion r;
	XMStoreFloat4(&r, DirectX::XMVectorScale(ToXMVECTOR(), mult));
	return r;
}

Quaternion Quaternion::operator/(const Quaternion& vec) const
{
	Quaternion r;
	XMVECTOR div = XMLoadFloat4(&vec);
	div = XMQuaternionInverse(div);

	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMStoreFloat4(&r, DirectX::XMQuaternionMultiply(div, ToXMVECTOR()));
	return r;
}

Quaternion& Quaternion::operator+=(const Quaternion& vec)
{
	XMVECTOR v = XMVectorAdd(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Quaternion& Quaternion::operator-=(const Quaternion& vec)
{
	XMVECTOR v = XMVectorSubtract(ToXMVECTOR(), vec.ToXMVECTOR());
	XMStoreFloat4(this, v);
	return *this;
}

Quaternion& Quaternion::operator*=(const Quaternion& vec)
{
	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMVECTOR r = XMQuaternionMultiply(vec.ToXMVECTOR(), ToXMVECTOR());
	XMStoreFloat4(this, r);
	return *this;
}
Quaternion& Quaternion::operator*=(const float mult)
{
	XMStoreFloat4(this, XMVectorScale(ToXMVECTOR(), mult));
	return *this;
}

Quaternion& Quaternion::operator/=(const Quaternion& vec)
{
	if (vec.x == 0.0f || vec.y == 0.0f || vec.z == 0.0f || vec.w == 0.0f) Debug::Throw("Divide by zero.");

	XMVECTOR div = vec.ToXMVECTOR();
	div = DirectX::XMQuaternionInverse(div);
	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMStoreFloat4(this, DirectX::XMQuaternionMultiply(div, ToXMVECTOR()));
	return *this;
}

bool Quaternion::operator==(const Quaternion& quat) const
{
	return DirectX::XMVector4Equal(ToXMVECTOR(), quat.ToXMVECTOR());
}

bool Quaternion::operator!=(const Quaternion& quat) const
{
	return DirectX::XMVector4NotEqual(ToXMVECTOR(), quat.ToXMVECTOR());
}

void Quaternion::Clamp(const Quaternion& min, const Quaternion& max)
{
	XMVECTOR x = DirectX::XMVectorClamp(ToXMVECTOR(), min.ToXMVECTOR(), max.ToXMVECTOR());
	XMStoreFloat4(this, x);
}

Quaternion Quaternion::Normalize() const
{
	Quaternion q;
	XMStoreFloat4(&q, DirectX::XMQuaternionNormalize(ToXMVECTOR()));
	return q;
}

Quaternion Quaternion::Normalize(Quaternion& quat)
{
	Quaternion q;
	XMStoreFloat4(&quat, DirectX::XMQuaternionNormalize(quat.ToXMVECTOR()));
	return q;
}

Quaternion Quaternion::Reverse() const
{
	Quaternion q;
	XMStoreFloat4(&q, DirectX::XMQuaternionConjugate(ToXMVECTOR()));
	return q;
}

Quaternion Quaternion::Reverse(Quaternion& quat)
{
	Quaternion q;
	XMStoreFloat4(&q, DirectX::XMQuaternionConjugate(quat.ToXMVECTOR()));
	return q;
}

Quaternion Quaternion::InverseQuaternion() const
{
	Quaternion q;
	XMStoreFloat4(&q, DirectX::XMQuaternionInverse(ToXMVECTOR()));
	return q;
}

Quaternion Quaternion::InverseQuaternion(Quaternion& quat)
{
	Quaternion q;
	XMStoreFloat4(&q, DirectX::XMQuaternionInverse(quat.ToXMVECTOR()));
	return q;
}

Vector3 Quaternion::ToEulerRadian()
{
	const float xx = x * x;
	const float yy = y * y;
	const float zz = z * z;

	const float m31 = 2.f * x * z + 2.f * y * w;
	const float m32 = 2.f * y * z - 2.f * x * w;
	const float m33 = 1.f - 2.f * xx - 2.f * yy;

	const float cy = sqrtf(m33 * m33 + m31 * m31);
	const float cx = atan2f(-m32, cy);
	if (cy > 16.f * FLT_EPSILON)
	{
		const float m12 = 2.f * x * y + 2.f * z * w;
		const float m22 = 1.f - 2.f * xx - 2.f * zz;

		return Vector3(cx, atan2f(m31, m33), atan2f(m12, m22));
	}
	else
	{
		const float m11 = 1.f - 2.f * yy - 2.f * zz;
		const float m21 = 2.f * x * y - 2.f * z * w;

		return Vector3(cx, 0.f, atan2f(-m21, m11));
	}
}

Vector3 Quaternion::ToEulerRadian(Quaternion& quat)
{
	return quat.ToEulerRadian();
}

Quaternion Quaternion::ConvertFromEulerAngle(float x, float y, float z, bool convert_deg_to_rad)
{
	if (convert_deg_to_rad)
	{
		x = Math::Deg2Rad(x);
		y = Math::Deg2Rad(y);
		z = Math::Deg2Rad(z);
	}
	Quaternion quat;
	XMStoreFloat4(&quat, DirectX::XMQuaternionRotationRollPitchYaw(x, y, z));
	return quat;
}

Quaternion Quaternion::ConvertFromEulerAngle(Vector3 euler, bool convert_deg_to_rad)
{
	if (convert_deg_to_rad)
	{
		euler = Math::Deg2Rad(euler);
	}
	return ConvertFromEulerAngle(euler.x, euler.y, euler.z, false);
}

Quaternion Quaternion::Slerp(Quaternion& q1, Quaternion& q2, float t)
{
	Quaternion r;
	XMStoreFloat4(&r, DirectX::XMQuaternionSlerp(q1.ToXMVECTOR(), q2.ToXMVECTOR(), t));
	return r;
}

float Quaternion::GetRadianBetween(Quaternion& other)
{
	// DirectXMath´Â ¿À¸¥¼Õ ÁÂÇ¥°è, °ö¼À ¹æÇâ ¹Ý´ë
	XMVECTOR r = DirectX::XMQuaternionMultiply(other.ToXMVECTOR(), DirectX::XMQuaternionConjugate(ToXMVECTOR()));

	float rs = XMVectorGetW(r);
	r = XMVector3Length(r);
	return 2.0f * atan2f(XMVectorGetX(r), rs);
}

float Quaternion::GetRadianBetween(Quaternion& q1, Quaternion& q2)
{
	return q1.GetRadianBetween(q2);
}

Quaternion Quaternion::ConvertFromAxisAngle(Vector3 axis, float radian)
{
	Quaternion r;
	XMStoreFloat4(&r, DirectX::XMQuaternionRotationAxis(axis.ToXMVECTOR(), radian));
	return r;
}


Quaternion operator*(const int mult, Quaternion vec)
{
	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), (float)mult);
	Quaternion r;
	XMStoreFloat4(&r, v);
	return r;
}

Quaternion operator*(const float mult, Quaternion vec)
{
	XMVECTOR v = XMVectorScale(vec.ToXMVECTOR(), mult);
	Quaternion r;
	XMStoreFloat4(&r, v);
	return r;
}
