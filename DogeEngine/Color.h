#pragma once
#include "DirectXFramework.h"

// Todo
// 1. HSV 러프

struct Color
{
	float r, g, b, a;

	Color() : r(1.0f), g(1.0f), b(1.0f), a(1.0f) {}
	Color(float r, float g, float b, float a = 1.0f) : r(r), g(g), b(b), a(a) {}
	Color(float x) : r(x), g(x), b(x), a(1.0f) {}

	Color(const Color&) = default;
	Color& operator=(const Color&) = default;
	Color(Color&&) noexcept = default;
	Color& operator=(Color&&) noexcept = default;

	XMFLOAT4 ToXMFLOAT4() const;
	XMVECTOR ToXMVECTOR() const;
	XMCOLOR ToXMCOLOR() const;

	bool operator==(const Color& color) const;
	bool operator!=(const Color& color);


	static Color Lerp(const Color& start, const Color& end, float t);
	// 정수형 컬러는 1 ~ 255로, 부동소수점형은 0.0 ~ 1.0으로 표현한다.
	static Color ConvertByteColorToFloatColor(int r, int g, int b, int a = 255);



	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(r, g, b, a);
	}
};