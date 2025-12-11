#pragma once
#include "DirectXFramework.h"
#include "SerializeFramework.h"
#include "Vector3.h"
#include "Quaternion.h"

// Memo
// 1. 왼손좌표계, 행우선

class Matrix : public XMFLOAT4X4
{
public:
	Matrix() noexcept : XMFLOAT4X4(1.f, 0, 0, 0, 0, 1.f, 0, 0, 0, 0, 1.f, 0, 0, 0, 0, 1.f) {}

	Matrix(const XMFLOAT4X4& M) noexcept { memcpy(this, &M, sizeof(XMFLOAT4X4)); }
	Matrix(const XMMATRIX& M) noexcept { memcpy(this, &M, sizeof(XMFLOAT4X4)); }

	Matrix(const Matrix&) = default;
	Matrix& operator=(const Matrix&) = default;

	Matrix(Matrix&&) = default;
	Matrix& operator=(Matrix&&) = default;

	operator XMMATRIX() const noexcept { return XMLoadFloat4x4(this); }
	XMMATRIX ToXMMATRIX() const;

	bool operator==(const Matrix& M) const noexcept;
	bool operator!=(const Matrix& M) const noexcept;

	Matrix& operator=(const XMFLOAT3X3& M) noexcept;
	Matrix& operator=(const XMFLOAT4X3& M) noexcept;
	Matrix& operator+=(const Matrix& M) noexcept;
	Matrix& operator-=(const Matrix& M) noexcept;
	Matrix& operator*=(const Matrix& M) noexcept;
	Matrix& operator*=(float S) noexcept;
	Matrix& operator/=(float S) noexcept;
	Matrix& operator/=(const Matrix& M) noexcept;
	Matrix operator+() const noexcept { return *this; }
	Matrix operator-() const noexcept;

	bool Decompose(class Vector3& scale, class Quaternion& rotation, class Vector3& translation) noexcept;
	// 전치
	Matrix Transpose() const noexcept;
	// 역행렬
	Matrix Invert() const noexcept;

	static Matrix CreateTranslation(const class Vector3& position) noexcept;
	static Matrix CreateTranslation(float x, float y, float z) noexcept;

	static Matrix CreateScale(const class Vector3& scales) noexcept;
	static Matrix CreateScale(float xs, float ys, float zs) noexcept;

	static Matrix CreateFromQuaternion(const class Quaternion& quat) noexcept;
	static Matrix CreateFromQuaternion(const XMVECTOR& quat) noexcept;
	static Matrix CreateFromYawPitchRoll(float yaw, float pitch, float roll) noexcept;
	static Matrix CreateFromYawPitchRoll(const class Vector3& angles) noexcept;



	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(_11, _12, _13, _14, _21, _22, _23, _24, _31, _32, _33, _34, _41, _42, _43, _44);
	}
};

// Binary operators
Matrix operator+ (const Matrix& M1, const Matrix& M2) noexcept;
Matrix operator- (const Matrix& M1, const Matrix& M2) noexcept;
Matrix operator* (const Matrix& M1, const Matrix& M2) noexcept;
Matrix operator* (const Matrix& M, float S) noexcept;
Matrix operator/ (const Matrix& M, float S) noexcept;
Matrix operator/ (const Matrix& M1, const Matrix& M2) noexcept;
Matrix operator* (float S, const Matrix& M) noexcept;

Vector3 operator*(const Vector3& vec, const Matrix& mat) noexcept;