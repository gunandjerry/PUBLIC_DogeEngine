#pragma once
#include "DirectXFramework.h"
#include "SerializeFramework.h"


struct Vector3;
struct Quaternion;

struct Vector2 : public XMFLOAT2
{
	Vector2() noexcept : XMFLOAT2(0.f, 0.f) {}
	Vector2(float v) : XMFLOAT2(v, v) {}
	Vector2(float x, float y) : XMFLOAT2(x, y) {}
	Vector2(const Vector3& vec);
	Vector2(const XMFLOAT2& vec) : XMFLOAT2(vec) {}

	Vector2(const Vector2&) = default;
	Vector2& operator=(const Vector2&) = default;
	Vector2(Vector2&&) = default;
	Vector2& operator=(Vector2&&) = default;

	XMFLOAT2 ToXMFLOAT2() const;
	XMVECTOR ToXMVECTOR() const;
	operator XMVECTOR() const noexcept;

	Vector2 operator-();

	Vector2 operator+(const Vector2& vec) const;
	Vector3 operator+(const Vector3& vec) const;
	//Vector2 operator+(const int val) const;
	//Vector2 operator+(const float val) const;

	Vector2 operator-(const Vector2& vec) const;
	Vector3 operator-(const Vector3& vec) const;
	//Vector2 operator-(const int val) const;
	//Vector2 operator-(const float val) const;

	Vector2 operator*(const Vector2& vec) const;
	Vector3 operator*(const Vector3& vec) const;
	Vector2 operator*(const int mult) const;
	Vector2 operator*(const float mult) const;

	Vector2 operator/(const Vector2& vec) const;
	Vector2 operator/(const int divide) const;
	Vector2 operator/(const float divide) const;

	Vector2& operator+=(const Vector2& vec);
	Vector2& operator-=(const Vector2& vec);
	Vector2& operator*=(const Vector2& vec);
	Vector2& operator*=(const float mult);
	Vector2& operator/=(const Vector2& vec);
	Vector2& operator/=(const float divide);

	bool operator==(const Vector2& vec) const;
	bool operator!=(const Vector2& vec) const;

	float DotProduct(const Vector2& vec) const;
	Vector2 Reflect(const Vector2& normal) const;

	float DistanceTo(const Vector2& vec) const;
	float DistanceToSquare(const Vector2& vec) const;
	float Magnitude() const;
	float MagnitudeSquare() const;

	Vector3 ToVector3() const;
	Vector2 Normalize() const;

	void Clamp(const Vector2& min, const Vector2& max);

	static Vector2 Right();
	static Vector2 Up();
	static Vector2 Down();
	static Vector2 Left();
	static Vector2 One();
	static Vector2 Zero();

	void AddToAllElement(float amount);

	Vector2 Rotate(const Quaternion& quat) const;
	Vector2 RotateAt(Vector2 anchor, const Quaternion& quat) const;
	Vector2 Reverse() const;

	// p : ÁøÇàµµ (0 ~ 1)
	static Vector2 Lerp(Vector2 start, Vector2 end, float t);
	static Vector2 SmoothDamp(Vector2 current, Vector2 target, Vector2& currentVelocity, float smoothTime, float maxSpeed = 0xFFFFFFFF);


	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(x, y);
	}
};

//Vector2 operator+(const int val, Vector2 v);
//Vector2 operator+(const float val, Vector2 v);

//Vector2 operator-(const int val, Vector2 v);
//Vector2 operator-(const float val, Vector2 v);

Vector2 operator*(const int mult, Vector2 vec);
Vector2 operator*(const float mult, Vector2 vec);