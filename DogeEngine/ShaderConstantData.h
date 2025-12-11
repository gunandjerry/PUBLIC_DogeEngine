#pragma once
#include "DogeDefines.h"
#include "DirectXFramework.h"
#include "DataBindingInfo.h"
#include "DebugManager.h"

DOGE_NAMESPACE_BEGIN

template <typename DataContainer>
class ShaderConstantData
{
	DataContainer container;
	DataBindingInfo binding_info;
	ID3D11Buffer* buffer;

	bool unbind_automatically{ false };
public:
	ShaderConstantData(ID3D11Device* device, bool unbind_automatically = false);
	~ShaderConstantData();

private:
	void UnbindData(ID3D11DeviceContext* device_context, BindingStage stage, uint slot);
public:
	void BindData(ID3D11DeviceContext* device_context, BindingStage stage, uint slot);
	DataContainer& GetContainer() { return container; }
	void Update(ID3D11DeviceContext* device_context);
};

template<typename DataContainer>
inline ShaderConstantData<DataContainer>::ShaderConstantData(ID3D11Device* device, bool unbind_automatically)
{
	this->unbind_automatically = unbind_automatically;

	HRESULT hr = S_OK;

	D3D11_BUFFER_DESC desc{};
	desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.ByteWidth = sizeof(DataContainer);
	desc.CPUAccessFlags = 0;

	hr = device->CreateBuffer(&desc, nullptr, &buffer);
	if (FAILED(hr)) Debug::LogError("Failed to create constant buffer.");
}

template<typename DataContainer>
inline ShaderConstantData<DataContainer>::~ShaderConstantData()
{
	SafeRelease(&buffer);
}

template<typename DataContainer>
inline void ShaderConstantData<DataContainer>::UnbindData(ID3D11DeviceContext* device_context, BindingStage stage, uint slot)
{
	switch (stage)
	{
	case BindingStage::Vertex:
		device_context->VSSetConstantBuffers(slot, 0, nullptr);
		Debug::LogDebug("Unbind buffer from vertex shader.");
		break;
	case BindingStage::Pixel:
		device_context->PSSetConstantBuffers(slot, 0, nullptr);
		Debug::LogDebug("Unbind buffer from pixel shader.");
		break;
	case BindingStage::Compute:
		device_context->CSSetConstantBuffers(slot, 0, nullptr);
		Debug::LogDebug("Unbind buffer from compute shader.");
		break;
	default:
		return;
	}

	binding_info.is_binding = false;
}

template<typename DataContainer>
inline void ShaderConstantData<DataContainer>::BindData(ID3D11DeviceContext* device_context, BindingStage stage, uint slot)
{
	if (unbind_automatically == true && binding_info.is_binding == true)
	{
		UnbindData(device_context, binding_info.stage, binding_info.slot);
	}

	switch (stage)
	{
	case BindingStage::Vertex:
		device_context->VSSetConstantBuffers(slot, 1, &buffer);
		break;
	case BindingStage::Pixel:
		device_context->PSSetConstantBuffers(slot, 1, &buffer);
		break;
	case BindingStage::Compute:
		device_context->CSSetConstantBuffers(slot, 1, &buffer);
		break;
	default:
		return;
	}

	binding_info.is_binding = true;
	binding_info.slot = slot;
	binding_info.stage = stage;
}

template<typename DataContainer>
inline void ShaderConstantData<DataContainer>::Update(ID3D11DeviceContext* device_context)
{
	device_context->UpdateSubresource(buffer, 0, nullptr, &container, 0, 0);
}

DOGE_NAMESPACE_END