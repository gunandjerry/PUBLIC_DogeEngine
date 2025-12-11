#include "TextRenderer.h"
#include "Core.h"
#include "RenderingManager.h"
#include "WindowManager.h"

DOGE_NAMESPACE_BEGIN

TextRenderer::TextRenderer()
{
}
TextRenderer::~TextRenderer()
{
	SafeRelease(&text_layout);
	SafeRelease(&text_format);
}

void TextRenderer::SetText(std::wstring_view text)
{
	text = text;
	is_text_changed = true;
}

void TextRenderer::SetAlignment(TextAlignHorizontal horizontal, TextAlignVertical vertical)
{
	align_vertical = vertical;
	align_horizontal = horizontal;
	is_text_changed = true;
}
void TextRenderer::SetWeight(FontWeight weight)
{
	this->weight = weight;
	is_text_changed = true;
}
void TextRenderer::SetStyle(FontStyle style)
{
	this->style = style;
	is_text_changed = true;
}
void TextRenderer::SetFontSize(float size)
{
	font_size = size;
	is_text_changed = true;
}
void TextRenderer::SetFont(CustomFont* font)
{
	this->font = font;
	is_text_changed = true;
}

DWRITE_FONT_WEIGHT TextRenderer::ConvertFontWeight()
{
	switch (weight)
	{
	case FontWeight::Thin:
		return DWRITE_FONT_WEIGHT::DWRITE_FONT_WEIGHT_LIGHT;
	case FontWeight::Normal:
		return DWRITE_FONT_WEIGHT::DWRITE_FONT_WEIGHT_NORMAL;
	case FontWeight::Bold:
		return DWRITE_FONT_WEIGHT::DWRITE_FONT_WEIGHT_BOLD;
	case FontWeight::HeavyBold:
		return DWRITE_FONT_WEIGHT::DWRITE_FONT_WEIGHT_HEAVY;
	}

	return DWRITE_FONT_WEIGHT::DWRITE_FONT_WEIGHT_NORMAL;
}

DWRITE_FONT_STYLE TextRenderer::ConvertFontStyle()
{
	switch (style)
	{
	case FontStyle::Normal:
		return DWRITE_FONT_STYLE::DWRITE_FONT_STYLE_NORMAL;
	case FontStyle::Italic:
		return DWRITE_FONT_STYLE::DWRITE_FONT_STYLE_ITALIC;
	case FontStyle::Oblique:
		return DWRITE_FONT_STYLE::DWRITE_FONT_STYLE_OBLIQUE;
	}

	return DWRITE_FONT_STYLE::DWRITE_FONT_STYLE_NORMAL;
}

void TextRenderer::CreateGlyphTexture()
{
	SafeRelease(&text_format);
	SafeRelease(&text_layout);

	IDWriteFactory3* dw_factory = Core::GetInstance().GetRenderingManager().GetDirectWriteFactory();
	ID3D11Device* d3d_device = Core::GetInstance().GetRenderingManager().GetDevice();

	if (font == nullptr)
	{
		// 커스텀 폰트를 사용하지 않을 경우, 시스템 기본 폰트 Arial을 사용함.
		dw_factory->CreateTextFormat(
			L"Arial",
			nullptr, // 컬렉션이 없으면 시스템 폰트
			ConvertFontWeight(),
			ConvertFontStyle(),
			DWRITE_FONT_STRETCH_NORMAL, // 글자 너비
			font_size,
			nullptr, // 언어-지역 식별자. nullptr를 넣으면 시스템 설정을 사용한다. 폰트에 따라 "ko-KR" 식별자가 문제를 일으킬 가능성이 있음.
			&text_format
		);
	}
	else
	{
		dw_factory->CreateTextFormat(
			font->font_name.c_str(),
			font->font_collection.Get(),
			ConvertFontWeight(),
			ConvertFontStyle(),
			DWRITE_FONT_STRETCH_NORMAL,
			font_size,
			nullptr,
			&text_format
		);
	}




	// 스왑체인 버퍼 크기(뷰포트)를 기준으로 텍스쳐를 생성한다는데, 이유는 모르겠다..
	SizeF window_size = Core::GetInstance().GetWindowManager().GetMainWindowClientSize();
	dw_factory->CreateTextLayout(
			text.c_str(), static_cast<UINT32>(text.length()), text_format,
			window_size.width, window_size.height, &text_layout);

	// 글리프(그림으로 취급할 글자) 런 분석 객체 생성
	ComPtr<IDWriteGlyphRunAnalysis> glyph_run_analysis;
	DWRITE_GLYPH_RUN glyph_run;
	UINT16 glyph_index{ 0 };
	glyph_run.fontFace = font->font_face.Get();
	glyph_run.glyphIndices = &glyph_index;
	glyph_run.glyphCount = 0;
	glyph_run.fontEmSize = font_size;

	// 여기서 transform에 행렬 넣으면 변환돼서 그려지는듯
	dw_factory->CreateGlyphRunAnalysis(&glyph_run, 1.0f, NULL, DWRITE_RENDERING_MODE_DEFAULT, DWRITE_MEASURING_MODE_NATURAL, 0.0f, 0.0f, glyph_run_analysis.GetAddressOf());

	// 글리프 비트맵 데이터 추출
	RECT texture_bounds;
	glyph_run_analysis->GetAlphaTextureBounds(DWRITE_TEXTURE_CLEARTYPE_3x1, &texture_bounds);
	UINT32 tex_width = texture_bounds.right - texture_bounds.left;
	UINT32 tex_height = texture_bounds.bottom - texture_bounds.top;

	std::vector<BYTE> alphaData(tex_width * tex_height);
	glyph_run_analysis->CreateAlphaTexture(DWRITE_TEXTURE_CLEARTYPE_3x1, &texture_bounds, alphaData.data(), alphaData.size());

	// 텍스쳐 생성
	D3D11_TEXTURE2D_DESC desc = {};
	desc.Width = tex_width;
	desc.Height = tex_height;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_R8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

	D3D11_SUBRESOURCE_DATA init_data = {};
	init_data.pSysMem = alphaData.data();
	init_data.SysMemPitch = tex_width;

	d3d_device->CreateTexture2D(&desc, &init_data, &glyph_texture);

	// 이제 glyph_texture를 렌더 타겟에 그리면 된다...
}

DOGE_NAMESPACE_END