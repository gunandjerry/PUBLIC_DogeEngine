#include "VertexShader.h"
#include "DebugManager.h"
#include "Core.h"
#include "RenderingManager.h"

DOGE_NAMESPACE_BEGIN

VertexShader::VertexShader(std::wstring_view _path, std::vector<D3D11_INPUT_ELEMENT_DESC>& input_desc)
{
	std::filesystem::path path(_path);

	if (std::filesystem::exists(path) == false)
	{
		Debug::LogError("Failed to find shader file.");
		return;
	}

	ID3DBlob* buffer{ nullptr };
	HRESULT hr = S_OK;

	DWORD dwShaderFlags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
	// 컴파일러인지 뭔지가 업데이트되면서 D3DCOMPILE_DEBUG 플래그가 작동을 안 해서 Visual Studio Visual Analyer로 셰이더 코드 컴파일 디버깅이 안 된다고 함.
	dwShaderFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	std::string _extension = path.extension().string();
	if (_extension == ".cso")
	{
		hr = D3DReadFileToBlob(path.c_str(), &buffer);
	}
	else
	{
		hr = D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "main", "vs_5_0", dwShaderFlags, 0, &buffer, nullptr);
	}

	if (FAILED(hr))
	{
		Debug::LogError("Failed to load vertex shader file.");
		buffer->Release();
		return;
	}

	ID3D11Device* d3d_device = Core::GetInstance().GetRenderingManager().GetDevice();

	// Create vertex shader
	hr = d3d_device->CreateVertexShader(buffer->GetBufferPointer(), buffer->GetBufferSize(), NULL, &shader);
	if (FAILED(hr))
	{
		Debug::LogError("Failed to create vertex shader.");
		buffer->Release();
		return;
	}

	// Create input layer
	D3D11_INPUT_ELEMENT_DESC* _input_desc = &input_desc[0];
	hr = d3d_device->CreateInputLayout(_input_desc, input_desc.size(), buffer->GetBufferPointer(), buffer->GetBufferSize(), &input_layout);
	if (FAILED(hr))
	{
		Debug::LogError("Failed to create input layout.");
		buffer->Release();
		return;
	}

	buffer->Release();
}

VertexShader::~VertexShader()
{
	SafeRelease(&input_layout);
	SafeRelease(&shader);
}

DOGE_NAMESPACE_END