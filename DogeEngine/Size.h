#pragma once
#include "WinAPIFramework.h"
#include "DogeDefines.h"

struct SizeF
{
	float width, height;

	SizeF() : width(0), height(0) {}
	SizeF(float width, float height) : width(width), height(height) {}
	SizeF(RECT rect)
	{
		width = (float)(rect.right - rect.left);
		height = (float)(rect.bottom - rect.top);
	}
	SizeF& operator=(const RECT& rect)
	{
		width = (float)(rect.right - rect.left);
		height = (float)(rect.bottom - rect.top);
		return *this;
	}

	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(width, height);
	}
};

struct SizeU
{
	uint width, height;

	SizeU() : width(0), height(0) {}
	SizeU(uint width, uint height) : width(width), height(height) {}
	SizeU(RECT rect)
	{
		width = rect.right - rect.left;
		height = rect.bottom - rect.top;
	}
	SizeU& operator=(const RECT& rect)
	{
		width = rect.right - rect.left;
		height = rect.bottom - rect.top;
		return *this;
	}


	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(width, height);
	}
};