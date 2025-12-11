#pragma once
#include <vector>
#include <string>
#include <filesystem>
#include "DirectXFramework.h"
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

struct VertexShader {
private:
	ID3D11InputLayout* input_layout;
	ID3D11VertexShader* shader;
public:
	VertexShader(std::wstring_view path, std::vector<D3D11_INPUT_ELEMENT_DESC>& input_desc);
	~VertexShader();

	ID3D11InputLayout* GetInputLayout() { return input_layout; }
	ID3D11VertexShader* GetShader() { return shader; }
};

DOGE_NAMESPACE_END

using VertexShader = DogeEngine::VertexShader;