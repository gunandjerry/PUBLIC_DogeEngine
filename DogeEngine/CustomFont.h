#pragma once
#include <string>
#include "DogeDefines.h"
#include "DirectXFramework.h"

// Memo
// 1. IDWriteTextFormat만 사용하더라도 시스템에 설치된 폰트는 사용할 수 있다. IDWriteFontSet과 IDWriteFontCollection은 임의의 폰트 파일로부터 폰트를 메모리에 로드해 사용하기 위한 인터페이스이다.

DOGE_NAMESPACE_BEGIN

struct CustomFont
{
	ComPtr<IDWriteFontSet> font_set = nullptr;
	ComPtr<IDWriteFontCollection1> font_collection = nullptr;
	ComPtr<IDWriteFontFace3> font_face = nullptr;
	std::wstring font_name;

	CustomFont(std::wstring_view path);
};

DOGE_NAMESPACE_END

using CustomFont = DogeEngine::CustomFont;