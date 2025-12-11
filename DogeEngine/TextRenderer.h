#pragma once
#include <string>
#include "DogeDefines.h"
#include "SerializeFramework.h"
#include "DirectXFramework.h"
#include "Component.h"
#include "Vector2.h"
#include "CustomFont.h"
#include "Color.h"
#include "GlyphTexture.h"

// Memo
// 1. 그리프 텍스쳐 방식(미리 글자를 렌더링한 텍스쳐를 생성하고, 이를 렌더타겟에 출력) 을 사용하므로, 출력할 문자열 혹은 폰트 설정을 바꿀 때마다 텍스쳐를 다시 생성한다. 따라서 자주 변하는 텍스트는 여러 개의 텍스트 렌더러를 추가해놓고 enable을 토글하는 식으로 사용하는 게 바람직하다.
// 2. 아이디어1. Set류 함수를 호출하면 is_changed 플래그를 세우고, 매 프레임 그리기 전에 is_changed가 켜져 있으면 CreateGlyphTexture를 호출하는 방식

DOGE_NAMESPACE_BEGIN

enum class TextAlignVertical { Top, Center, Bottom };
enum class TextAlignHorizontal { Left, Center, Right };
enum class FontWeight { Thin, Normal, Bold, HeavyBold };
enum class FontStyle { Normal, Italic, Oblique };

class DrawingManager;

class TextRenderer : public Component
{
	TextAlignVertical align_vertical = TextAlignVertical::Top;
	TextAlignHorizontal align_horizontal = TextAlignHorizontal::Left;
	FontWeight weight = FontWeight::Normal;
	FontStyle style = FontStyle::Normal;

	CustomFont* font = nullptr;
	float font_size = 20.0f;
	Color color{ 0, 0, 0, 1 };

	std::wstring text;

	IDWriteTextFormat* text_format{ nullptr };
	IDWriteTextLayout* text_layout{ nullptr };
	ID3D11Texture2D* glyph_texture{ nullptr };

	bool is_text_changed{ false };

public:
	TextRenderer();
	~TextRenderer();

	void SetText(std::wstring_view text);
	void SetAlignment(TextAlignHorizontal horizontal = TextAlignHorizontal::Left, TextAlignVertical vertical = TextAlignVertical::Top);
	void SetWeight(FontWeight weight);
	void SetStyle(FontStyle style);
	void SetFontSize(float size);
	// 그릴 때 nullptr면 기본 폰트(arial, DrawingManager 참고)를 사용함
	void SetFont(CustomFont* font);


private:
	DWRITE_FONT_WEIGHT ConvertFontWeight();
	DWRITE_FONT_STYLE ConvertFontStyle();
	void CreateGlyphTexture();




};

DOGE_NAMESPACE_END

using TextRenderer = DogeEngine::TextRenderer;
using TextAlignVertical = DogeEngine::TextAlignVertical;
using TextAlignHorizontal = DogeEngine::TextAlignHorizontal;
using FontWeight = DogeEngine::FontWeight;
using FontStyle = DogeEngine::FontStyle;