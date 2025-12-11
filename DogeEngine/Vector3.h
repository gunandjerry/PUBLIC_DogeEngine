#pragma once
#include "DirectXFramework.h"
#include "PhysXFramework.h"

struct Vector2;
struct Quaternion;

struct Vector3 : public XMFLOAT3
{
	Vector3() noexcept : XMFLOAT3(0.f, 0.f, 0.f) {}
	Vector3(float v) noexcept : XMFLOAT3(v, v, v) {}
	Vector3(float x, float y, float z) noexcept : XMFLOAT3(x, y, z) {}
	Vector3(const Vector2& vec);
	Vector3(const XMFLOAT3& vec) : XMFLOAT3(vec) {}

	Vector3(const Vector3&) = default;
	Vector3& operator=(const Vector3&) = default;
	Vector3(Vector3&&) = default;
	Vector3& operator=(Vector3&&) = default;
	Vector3(const px::PxVec3&);

	XMFLOAT3 ToXMFLOAT3() const { return *this; }
	Vector2 ToVector2() const;
	XMVECTOR ToXMVECTOR() const; // w 0.0f <- 주의
	XMVECTOR ToXMVECOTR_Homogeneous() const; // w 1.0f
	px::PxVec3 ToPxVec3() const;
	operator XMVECTOR() const;
	operator XMFLOAT3() const;
	operator px::PxVec3() const;

	Vector3 operator-() const;

	Vector3 operator+(const Vector3& vec) const;
	Vector3 operator+(const Vector2& vec) const;
	//Vector3 operator+(const int val) const;
	//Vector3 operator+(const float val) const;

	Vector3 operator-(const Vector3& vec) const;
	Vector3 operator-(const Vector2& vec) const;
	//Vector3 operator-(const int val) const;
	//Vector3 operator-(const float val) const;

	Vector3 operator*(const Vector3& vec) const;
	Vector3 operator*(const Vector2& vec) const;
	Vector3 operator*(const int mult) const;
	Vector3 operator*(const float mult) const;
	Vector3 operator*(const XMMATRIX& matrix) const;


	Vector3 operator/(const Vector3& vec) const;
	Vector3 operator/(const int divide) const;
	Vector3 operator/(const float divide) const;

	Vector3& operator+=(const Vector3& vec);
	Vector3& operator-=(const Vector3& vec);
	Vector3& operator*=(const Vector3& vec);
	Vector3& operator*=(const float mult);
	Vector3& operator*=(const XMMATRIX& matrix);
	Vector3& operator/=(const Vector3& vec);
	Vector3& operator/=(const float divide);

	bool operator==(const Vector3& vec) const;
	bool operator!=(const Vector3& vec) const;

	Vector3 CrossProduct(const Vector3& vec) const;
	float DotProduct(const Vector3& vec) const;
	static float DotProduct(const Vector3& v1, const Vector3& v2);
	Vector3 Reflect(const Vector3& normal) const;

	float DistanceTo(const Vector3& vec) const;
	float DistanceToSquare(const Vector3& vec) const;
	float Magnitude() const;
	float MagnitudeSquare() const;

	Vector3 Normalize() const;

	void Clamp(const Vector3& min, const Vector3& max);

	static Vector3 Right();
	static Vector3 Up();
	static Vector3 Down();
	static Vector3 Left();
	static Vector3 Forward();
	static Vector3 Back();
	static Vector3 One();
	static Vector3 Zero();

	static Vector3 Min();
	static Vector3 Max();

	void AddToAllElement(float amount);

	Vector3 Rotate(const Quaternion& quat) const;
	Vector3 RotateAt(Vector3 anchor, const Quaternion& quat) const;
	Vector3 Reverse() const;

	// p : 진행도 (0 ~ 1)
	static Vector3 Lerp(Vector3 start, Vector3 end, float t);
	static Vector3 SmoothDamp(Vector3 current, Vector3 target, Vector3& currentVelocity, float smoothTime, float maxSpeed = 0xFFFFFFFF);


	// 각각의 스칼라를 비교해서 조건에 맞는 놈을 대체
	void ReplaceWithBiggerScalar(Vector3 other);
	void ReplaceWithSmallerScalar(Vector3 other);

	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(x, y, z);
	}
};

//Vector3 operator+(const int val, Vector3 v);
//Vector3 operator+(const float val, Vector3 v);

//Vector3 operator-(const int val, Vector3 v);
//Vector3 operator-(const float val, Vector3 v);

Vector3 operator*(const int mult, Vector3 vec);
Vector3 operator*(const float mult, Vector3 vec);
Vector3 operator*(const XMMATRIX& matrix, Vector3 vec);
