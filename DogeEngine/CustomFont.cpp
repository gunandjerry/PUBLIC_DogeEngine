#include <filesystem>
#include "CustomFont.h"
#include "DebugManager.h"
#include "Core.h"
#include "RenderingManager.h"

DOGE_NAMESPACE_BEGIN

CustomFont::CustomFont(std::wstring_view path)
{
	std::filesystem::path p(path);
	if (std::filesystem::exists(p) == false)
	{
		Debug::LogError("Font file doesn't exist.");
		return;
	}

	// 이런 건 AddComponent에서 특수화로 DI로 주입하는게 맞다. 일단 테스트로
	IDWriteFactory3* dw_factory = Core::GetInstance().GetRenderingManager().GetDirectWriteFactory();
	IDWriteFontSetBuilder* builder = Core::GetInstance().GetRenderingManager().GetFontSetBuilder();
	ComPtr<IDWriteFontFile> font_file;

	dw_factory->CreateFontFileReference(path.data(), nullptr, &font_file);

	BOOL is_supported{};
	DWRITE_FONT_FILE_TYPE file_type{};
	UINT32 fonts_num{};

	font_file->Analyze(&is_supported, &file_type, nullptr, &fonts_num);

	if (is_supported == false)
	{
		Debug::LogError("Failed to create custom font.");
		return;
	}
	if (fonts_num == 0)
	{
		Debug::LogError("There is no font in the font file.");
		return;
	}
	if (fonts_num > 1)
	{
		Debug::LogError("DogeEngine does not support multi-font collection");
		return;
	}

	// font set을 만들기 전에 face index(아마 하나의 폰트 안에 굵기 따위로 종류가 나뉠 때 인덱스를 말하는 듯. 지금은 단일 폰트가 있는 폰트 콜렉션만 지원하므로, 0으로 고정한다.)를 지정한 font face reference를 만들어야 한다.
	ComPtr<IDWriteFontFaceReference> font_face_reference;
	dw_factory->CreateFontFaceReference(font_file.Get(), 0, DWRITE_FONT_SIMULATIONS_NONE, font_face_reference.GetAddressOf());
	builder->AddFontFaceReference(font_face_reference.Get());

	// font set, font collection 생성
	builder->CreateFontSet(font_set.GetAddressOf());
	dw_factory->CreateFontCollectionFromFontSet(font_set.Get(), font_collection.GetAddressOf());

	// 폰트 이름 구하기
	font_face_reference->CreateFontFace(&font_face);
	DWRITE_FONT_FACE_TYPE font_face_type = font_face->GetType();
	if (font_face_type != DWRITE_FONT_FACE_TYPE_TRUETYPE && font_face_type != DWRITE_FONT_FACE_TYPE_TRUETYPE_COLLECTION)
	{
		Debug::LogError("Failed to find valid font type.");
		return;
	}

	ComPtr<IDWriteLocalizedStrings> font_family_name;
	font_face->GetFamilyNames(&font_family_name);
	UINT32 index = 0;
	BOOL exists = FALSE;
	font_family_name->FindLocaleName(L"ko-KR", &index, &exists);
	if (exists == FALSE)
	{
		// ko-KR 로컬 이름을 찾을 수 없는 경우 en-us(0번)를 사용
		index = 0;
	}
	UINT32 length = 0;
	font_family_name->GetStringLength(index, &length);
	wchar_t* _font_name = new wchar_t[length + 1];
	font_family_name->GetString(index, _font_name, length + 1);

	font_name = _font_name;
	delete[] _font_name;
}

DOGE_NAMESPACE_END