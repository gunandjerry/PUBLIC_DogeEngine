#pragma once

struct RectF
{
	float left, top, right, bottom;

	RectF() : left(0), top(0), right(0), bottom(0) {}
	RectF(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}


	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(left, top, right, bottom);
	}
};