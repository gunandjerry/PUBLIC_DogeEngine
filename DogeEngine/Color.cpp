#include "Color.h"
#include "Math.h"


XMFLOAT4 Color::ToXMFLOAT4() const
{
	return XMFLOAT4{ r, g, b, a };
}

XMVECTOR Color::ToXMVECTOR() const
{
	return XMVectorSet(r, g, b, a);
}

XMCOLOR Color::ToXMCOLOR() const
{
	return XMCOLOR(r, g, b, a);
}

bool Color::operator==(const Color& color) const
{
	XMFLOAT4 f1 = ToXMFLOAT4();
	XMFLOAT4 f2 = color.ToXMFLOAT4();

	const XMVECTOR c1 = XMLoadFloat4(&f1);
	const XMVECTOR c2 = XMLoadFloat4(&f2);
	return XMColorEqual(c1, c2);
}

bool Color::operator!=(const Color& color)
{
	XMFLOAT4 f1 = ToXMFLOAT4();
	XMFLOAT4 f2 = color.ToXMFLOAT4();

	const XMVECTOR c1 = XMLoadFloat4(&f1);
	const XMVECTOR c2 = XMLoadFloat4(&f2);
	return XMColorNotEqual(c1, c2);
}

Color Color::Lerp(const Color& start, const Color& end, float t)
{
	float r = Math::Lerp(start.r, end.r, t);
	float g = Math::Lerp(start.g, end.g, t);
	float b = Math::Lerp(start.b, end.b, t);
	float a = Math::Lerp(start.a, end.a, t);

	return Color{ r,g,b,a };
}

Color Color::ConvertByteColorToFloatColor(int r, int g, int b, int a)
{
	return Color{ (float)r / 255.f, (float)g / 255.f, (float)b / 255.f, (float)a / 255.f };
}
