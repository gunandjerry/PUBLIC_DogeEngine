#pragma once
#include "DirectXFramework.h"

struct Vector2;
struct Vector3;
struct Quaternion;

struct Vector4 : public XMFLOAT4
{
	Vector4() noexcept : XMFLOAT4(0.f, 0.f, 0.f, 0.f) {}
	Vector4(float x, float y, float z, float w) noexcept : XMFLOAT4(x, y, z, w) {}
	Vector4(const XMFLOAT4& vec) : XMFLOAT4(vec) {}

	Vector4(const Vector4&) = default;
	Vector4& operator=(const Vector4&) = default;
	Vector4(Vector4&&) = default;
	Vector4& operator=(Vector4&&) = default;

	XMFLOAT4 ToXMFLOAT4() const;
	XMVECTOR ToXMVECTOR() const;
	operator XMVECTOR() const;

	Vector4 operator-() const;

	// Vector4를 클라이언트에서 사용할 일이 있을까?
	Vector4 operator+(const Vector4& vec) const;

	Vector4 operator-(const Vector4& vec) const;

	Vector4 operator*(const Vector4& vec) const;
	Vector4 operator*(const int mult) const;
	Vector4 operator*(const float mult) const;

	Vector4 operator/(const Vector4& vec) const;
	Vector4 operator/(const int divide) const;
	Vector4 operator/(const float divide) const;

	Vector4& operator+=(const Vector4& vec);
	Vector4& operator-=(const Vector4& vec);
	Vector4& operator*=(const Vector4& vec);
	Vector4& operator*=(const float mult);
	Vector4& operator/=(const Vector4& vec);
	Vector4& operator/=(const float divide);

	bool operator==(const Vector4& vec) const;
	bool operator!=(const Vector4& vec) const;

	Vector4 CrossProduct(const Vector4& vec1, const Vector4& vec2) const;
	float DotProduct(const Vector4& vec) const;
	Vector4 Reflect(const Vector4& normal) const;

	float DistanceTo(const Vector4& vec) const;
	float DistanceToSquare(const Vector4& vec) const;
	float Magnitude() const;
	float MagnitudeSquare() const;

	Vector2 ToVector2() const;
	Vector3 ToVector3() const;
	Vector4 Normalize() const;

	void Clamp(const Vector4& min, const Vector4& max);

	static Vector4 One();
	static Vector4 Zero();

	void AddToAllElement(float amount);

	Vector4 Reverse() const;

	// p : 진행도 (0 ~ 1)
	static Vector4 Lerp(Vector4 start, Vector4 end, float t);


	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(x, y, z, w);
	}
};

//Vector3 operator+(const int val, Vector3 v);
//Vector3 operator+(const float val, Vector3 v);

//Vector3 operator-(const int val, Vector3 v);
//Vector3 operator-(const float val, Vector3 v);

Vector4 operator*(const int mult, Vector4 vec);
Vector4 operator*(const float mult, Vector4 vec);