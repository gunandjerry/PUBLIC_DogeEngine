#pragma once
#include "DirectXFramework.h"
#include "PhysXFramework.h"


// Memo
// 1. PhysX는 오른손 좌표계, 엔진은 왼손 좌표계를 사용함.
//	ㄴ 근데 왜 PxQuat 그대로 전달해야 정상적으로 회전하지...?


struct Vector3;
struct Vector4;

struct Quaternion : public XMFLOAT4
{
    Quaternion() noexcept : XMFLOAT4(0, 0, 0, 1.f) {}
    Quaternion(float x, float y, float z, float w = 1.0f) noexcept : XMFLOAT4(x, y, z, w) {}
    Quaternion(const Vector3& vec, float scalar = 1.0f) noexcept;
    Quaternion(const Vector4& vec) noexcept;
	Quaternion(const XMFLOAT4& vec) : XMFLOAT4(vec) {}
    
    Quaternion(const Quaternion&) = default;
    Quaternion& operator=(const Quaternion&) = default;
    Quaternion(Quaternion&&) = default;
    Quaternion& operator=(Quaternion&&) = default;
	Quaternion& operator=(XMFLOAT4 vec);

	static Quaternion Identity();

	XMFLOAT4 ToXMFLOAT4() const;
    XMVECTOR ToXMVECTOR() const;
    operator XMVECTOR() const noexcept;
	px::PxQuat ToPxQuat() const;

	Quaternion operator-() const;

	Quaternion operator+(const Quaternion& vec) const;

	Quaternion operator-(const Quaternion& vec) const;

	Quaternion operator*(const Quaternion& vec) const;
	Quaternion operator*(const int mult) const;
	Quaternion operator*(const float mult) const;

	Quaternion operator/(const Quaternion& vec) const;

	Quaternion& operator+=(const Quaternion& vec);
	Quaternion& operator-=(const Quaternion& vec);
	Quaternion& operator*=(const Quaternion& vec);
	Quaternion& operator*=(const float mult);
	Quaternion& operator/=(const Quaternion& vec);

    bool operator==(const Quaternion& quat) const;
    bool operator!=(const Quaternion& quat) const;

	// 제대로 동작하는지 알 수 없음
	void Clamp(const Quaternion& min, const Quaternion& max);

	// 회전 축 벡터 크기 정규화 / 회전 각도에는 영향 없음.
	Quaternion Normalize() const;
	// 회전 축 벡터 크기 정규화 / 회전 각도에는 영향 없음.
	static Quaternion Normalize(Quaternion& quat);

	// 반대 방향으로 역회전 / 축 벡터의 방향 반전임 / Conjugate of quaternion
	Quaternion Reverse() const;
	// 반대 방향으로 역회전 / 축 벡터의 방향 반전임 / Conjugate of quaternion
	static Quaternion Reverse(Quaternion& quat);
	
	// 곱하면 항등 쿼터니언(0, 0, 0, 1)을 생성하는 역 쿼터니언 생성
	Quaternion InverseQuaternion() const;
	// 곱하면 항등 쿼터니언(0, 0, 0, 1)을 생성하는 역 쿼터니언 생성
	static Quaternion InverseQuaternion(Quaternion& quat);
	
	// 오일러 각으로 변환 / Y(yaw) -> X(pitch) -> Z(roll) 순으로 분해
	Vector3 ToEulerRadian();
	// 오일러 각으로 변환 / Y(yaw) -> X(pitch) -> Z(roll) 순으로 분해
	static Vector3 ToEulerRadian(Quaternion& quat);

	// 오일러 각을 쿼터니언으로 변환
	static Quaternion ConvertFromEulerAngle(float x, float y, float z, bool convert_deg_to_rad = true);
	// 오일러 각을 쿼터니언으로 변환
	static Quaternion ConvertFromEulerAngle(Vector3 euler, bool convert_deg_to_rad = true);

	// 구면보간
	static Quaternion Slerp(Quaternion& q1, Quaternion& q2, float t);

	// 두 쿼터니언 사이의 각도 반환 (쿼터니언의 축 벡터는 정규화되어있다고 가정)
	float GetRadianBetween(Quaternion& other);
	static float GetRadianBetween(Quaternion& q1, Quaternion& q2);

	// 특정 벡터 축을 기준으로 한 회전값으로 생성하기
	static Quaternion ConvertFromAxisAngle(Vector3 axis, float radian);




	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(x, y, z, w);
	}
};

Quaternion operator*(const int mult, Quaternion vec);
Quaternion operator*(const float mult, Quaternion vec);