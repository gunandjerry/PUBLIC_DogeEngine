#include "ShaderResourceManager.h"
#include "Texture.h"
#include "VertexShader.h"
#include "PixelShader.h"
#include "IMesh.h"

#include "Mesh.h"
#include "Bone.h"
#include "Material.h"
#include "Animator3D.h"
#include "BoneTransform.h"
#include "Camera.h"
#include "Transform.h"
#include "Light.h"

DOGE_NAMESPACE_BEGIN

ShaderResourceManager::ShaderResourceManager(IDXGISwapChain* swap_chain, ID3D11Device* device, ID3D11DeviceContext* device_context, SizeF init_texture_size)
{
	HRESULT hr = S_OK;
	uint width = (uint)init_texture_size.width;
	uint height = (uint)init_texture_size.height;

	CreateSwapChainTexture(swap_chain, device);
	ChangeDefaultViewportSize(init_texture_size.width, init_texture_size.height);
	SetDefaultViewport(device_context);
	CreateMainDepthStencilTexture(device, width, height);
	CreateDeferredGBufferTextures(device, width, height);
	CreateShadowMapTexture(device);

	CreateConstantBuffers(device);
	RegisterConstantBuffers(device_context);
}
ShaderResourceManager::~ShaderResourceManager()
{
	ReleaseSwapChainTexture();
	ReleaseMainDepthStencilTexture();
	ReleaseDeferredGBufferTexture();
	ReleaseShadowMapTexture();

	DeleteConstantBuffers();
}







void ShaderResourceManager::CreateSwapChainTexture(IDXGISwapChain* swap_chain, ID3D11Device* device)
{
	HRESULT hr = swap_chain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&swap_chain_texture);
	if (FAILED(hr)) Debug::LogError("Failed to get swap chain buffer.");
	hr = device->CreateRenderTargetView(swap_chain_texture, nullptr, &swap_chain_rtv);
	if (FAILED(hr)) Debug::LogError("Failed to create rtv of swap chain buffer.");
}
void ShaderResourceManager::ChangeDefaultViewportSize(float width, float height)
{
	default_viewport.Width = width;
	default_viewport.Height = height;
	default_viewport.TopLeftX = 0.0f;
	default_viewport.TopLeftY = 0.0f;
	default_viewport.MinDepth = 0.0f;
	default_viewport.MaxDepth = 1.0f;
}
void ShaderResourceManager::CreateMainDepthStencilTexture(ID3D11Device* device, uint width, uint height)
{
	main_depth_stencil_texture = new ShaderTexture2D(device, width, height, DXGI_FORMAT_D24_UNORM_S8_UINT, D3D11_USAGE_DEFAULT, D3D11_BIND_DEPTH_STENCIL);
	main_depth_stencil_texture->MakeDepthStencilView(device, DXGI_FORMAT_D24_UNORM_S8_UINT, 0);
}
void ShaderResourceManager::CreateDeferredGBufferTextures(ID3D11Device* device, uint width, uint height)
{
	/*for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		deferred_rendering_texture[i] = new ShaderTexture2D(device, width, height, DXGI_FORMAT_R32G32B32A32_FLOAT, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
		deferred_rendering_texture[i]->MakeRenderTargetView(device, DXGI_FORMAT_R32G32B32A32_FLOAT, 0);
		deferred_rendering_texture[i]->MakeShaderResourceView(device, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 1);
	}*/


	deferred_rendering_texture = new ShaderTexture2DArray(device, width, height, DEFERRED_RENDER_TARGET_NUM, DXGI_FORMAT_R32G32B32A32_FLOAT, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		deferred_rendering_texture->MakeRenderTargetView(device, i, DXGI_FORMAT_R32G32B32A32_FLOAT, 0);
		deferred_rendering_texture->MakeShaderResourceView(device, i, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 1); // 디버깅용...
	}
	deferred_rendering_texture->MakeShaderResourceViewBundle(device, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 1);
}
void ShaderResourceManager::CreateShadowMapTexture(ID3D11Device* device)
{
	uint shadow_map_width = (uint)shadow_map_size.width;
	uint shadow_map_height = (uint)shadow_map_size.height;
	shadow_map_viewport.Width = shadow_map_size.width;
	shadow_map_viewport.Height = shadow_map_size.height;
	shadow_map_viewport.MinDepth = 0.0f;
	shadow_map_viewport.MaxDepth = 1.0f;
	shadow_map_viewport.TopLeftX = 0;
	shadow_map_viewport.TopLeftY = 0;

	shadow_map_texture = new ShaderTexture2DArray(device, shadow_map_width, shadow_map_height, MAX_DIRECTIONAL_LIGHT, DXGI_FORMAT_R32_TYPELESS, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL);

	for (int i = 0; i < MAX_DIRECTIONAL_LIGHT; ++i)
	{
		shadow_map_texture->MakeDepthStencilView(device, i, DXGI_FORMAT_D32_FLOAT, 0); // 뎁스 스텐실 뷰는 한 장씩 등록
		shadow_map_texture->MakeShaderResourceView(device, i, DXGI_FORMAT_R32_FLOAT, 0, 1); // 디버깅용...
	}
	shadow_map_texture->MakeShaderResourceViewBundle(device, DXGI_FORMAT_R32_FLOAT, 0, 1); // 쉐이더 리소스 뷰로 쓸 때는 뭉탱이로 등록해도 됨.
}

void ShaderResourceManager::ReleaseSwapChainTexture()
{
	SafeRelease(&swap_chain_rtv);
	SafeRelease(&swap_chain_texture);
}
void ShaderResourceManager::ReleaseMainDepthStencilTexture()
{
	SafeDelete(&main_depth_stencil_texture);
}
void ShaderResourceManager::ReleaseDeferredGBufferTexture()
{
	/*for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		SafeDelete(&deferred_rendering_texture[i]);
	}*/

	SafeDelete(&deferred_rendering_texture);
}
void ShaderResourceManager::ReleaseShadowMapTexture()
{
	SafeDelete(&shadow_map_texture);
}

void ShaderResourceManager::ChangeTextureSize(IDXGISwapChain* swap_chain, ID3D11Device* device, SizeF new_size)
{
	uint width = (uint)new_size.width;
	uint height = (uint)new_size.height;

	ReleaseSwapChainTexture();

	HRESULT hr = swap_chain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0); // 기존 형식 유지하려면 UNKNOWN
	if (FAILED(hr))
	{
		Debug::LogError("Failed to resize buffer.");
	}
	
	CreateSwapChainTexture(swap_chain, device);

	ReleaseMainDepthStencilTexture();
	CreateMainDepthStencilTexture(device, width, height);

	ReleaseDeferredGBufferTexture();
	CreateDeferredGBufferTextures(device, width, height);
}

void ShaderResourceManager::ClearTextures(ID3D11DeviceContext* device_context, Color color)
{
	/*device_context->ClearRenderTargetView(swap_chain_rtv, &color.r);
	device_context->ClearDepthStencilView(main_depth_stencil_texture->GetDepthStencilView(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
	
	Color gbuffer_clear_color{ 0, 0, 0, 0 };
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		device_context->ClearRenderTargetView(deferred_rendering_texture[i]->GetRenderTargetView(), &gbuffer_clear_color.r);
	}
	for (int i = 0; i < MAX_DIRECTIONAL_LIGHT; ++i)
	{
		device_context->ClearDepthStencilView(shadow_map_texture->GetDepthStencilView(i), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
	}*/

	device_context->ClearRenderTargetView(swap_chain_rtv, &color.r);
	device_context->ClearDepthStencilView(main_depth_stencil_texture->GetDepthStencilView(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

	Color gbuffer_clear_color{ 0, 0, 0, 0 };
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		device_context->ClearRenderTargetView(deferred_rendering_texture->GetRenderTargetView(i), &gbuffer_clear_color.r);
	}
	for (int i = 0; i < MAX_DIRECTIONAL_LIGHT; ++i)
	{
		device_context->ClearDepthStencilView(shadow_map_texture->GetDepthStencilView(i), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
	}
}

void ShaderResourceManager::SetSkyboxTexture(ID3D11DeviceContext* device_context, Texture* texture)
{
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_SKYBOX, 1, texture->GetShaderResourceViewAddress());
}

void ShaderResourceManager::SimpleRendering_Stage0_ResetBinding(ID3D11DeviceContext* device_context)
{
	// 등록된 G버퍼와 쉐도우맵 리소스뷰 해제
	// 수동으로 안 빼도 알아서 빼주던데 워닝 뜨는 게 딱히 좋아보이진 않는다.
	ID3D11ShaderResourceView* null_srv{}; // 뺄 때 그냥 nullptr 넣으면 아무 것도 안 함. 이런 식으로 빼야 함.
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_DEFERRED_GBUFFER_START, 1, &null_srv);
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_SHADOW_MAP, 1, &null_srv);

	// 쉐도우 맵핑용 뷰포트 등록
	SetShadowMapViewport(device_context);
}

void ShaderResourceManager::SimpleRendering_Stage1_BakingShadowMap(ID3D11DeviceContext* device_context, int shadow_map_index)
{
	// 쉐도우맵 베이킹 준비
	device_context->OMSetRenderTargets(0, nullptr, shadow_map_texture->GetDepthStencilView(shadow_map_index));
}

void ShaderResourceManager::SimpleRendering_Stage2_BakingGBuffer(ID3D11DeviceContext* device_context)
{
	// 디폴트 뷰포트로 변환.
	SetDefaultViewport(device_context);

	// G버퍼에 출력 준비
	std::vector<ID3D11RenderTargetView*> targets;
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		targets.push_back(deferred_rendering_texture->GetRenderTargetView(i));
	}
	device_context->OMSetRenderTargets(DEFERRED_RENDER_TARGET_NUM, targets.data(), main_depth_stencil_texture->GetDepthStencilView());

	// 쉐도우맵은 리소스뷰로 역할 변경
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_SHADOW_MAP, 1, shadow_map_texture->GetShaderResourceViewBundleAddress());
}

void ShaderResourceManager::SimpleRendering_Stage3_FinalDeferredRendering(ID3D11DeviceContext* device_context)
{
	// 최종 출력 세팅
	device_context->OMSetRenderTargets(1, &swap_chain_rtv, nullptr);

	// 뎁스맵과 G버퍼는 리소스뷰로 역할 변경
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_DEPTH_MAP, 1, main_depth_stencil_texture->GetShaderResourceViewAddress());

	/*std::vector<ID3D11ShaderResourceView*> gbuffers;
	for (int i = 0; i < DEFERRED_RENDER_TARGET_NUM; ++i)
	{
		gbuffers.push_back(deferred_rendering_texture[i]->GetShaderResourceView());
	}
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_DEFERRED_GBUFFER_START, DEFERRED_RENDER_TARGET_NUM, gbuffers.data());*/
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_DEFERRED_GBUFFER_START, 1, deferred_rendering_texture->GetShaderResourceViewBundleAddress());
}

void ShaderResourceManager::SimpleRendering_Stage4_ForwardRendering(ID3D11DeviceContext* device_context)
{
	// 뎁스맵 다시 끼우기
	ID3D11ShaderResourceView* null_srv{};
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_DEPTH_MAP, 1, &null_srv);

	// 참고로 디퍼드 렌더링된 오브젝트에 의해 가려질 수 있기 때문에 뎁스맵은 초기화하면 안 됨.
	device_context->OMSetRenderTargets(1, &swap_chain_rtv, main_depth_stencil_texture->GetDepthStencilView());
}

void ShaderResourceManager::InputCameraTransformData(ID3D11DeviceContext* device_context, Camera* camera)
{
	TransformDataContainer& container = transform_data->GetContainer();
	container.camera_position = camera->GetTransform()->GetPosition();
	container.view_transform = XMMatrixTranspose(camera->GetViewMatrix());
	container.projection_transform = XMMatrixTranspose(camera->GetProjectionMatrix());

	// 절두체 컬링 등에 사용되므로 카메라 행렬의 역행렬은 반드시 구한다.
	container.inverse_view_transform = XMMatrixInverse(nullptr, container.view_transform);
	container.inverse_projection_transform = XMMatrixInverse(nullptr, container.projection_transform);
}

void ShaderResourceManager::InputObjectTransformData(ID3D11DeviceContext* device_context, Transform* transform, bool input_inverse_matrix)
{
	TransformDataContainer& tContainer = transform_data->GetContainer();
	tContainer.world_transform = XMMatrixTranspose(transform->GetWorldTransformMatrix());

	if (input_inverse_matrix)
	{
		tContainer.inverse_world_transform = XMMatrixInverse(nullptr, tContainer.world_transform);
	}
}

void ShaderResourceManager::InputLightData(std::vector<class Light*>& directional_lights, Camera* camera)
{
	LightDataContainer& container = light_data->GetContainer();

	uint size = directional_lights.size();

	Transform* camera_transform = camera->GetTransform();
	float forward_dist = 0;
	Vector3 light_look_at = camera_transform->GetPosition() + camera_transform->Forward() * forward_dist;
	float up_dist = 2000;
	Vector3 up_vector = Vector3::Up();

	container.directional_light_num = size;
	for (int i = 0; i < size; ++i)
	{
		if (i >= MAX_DIRECTIONAL_LIGHT) break;

		container.directional_light[i].color = directional_lights[i]->diffuseColor;
		container.directional_light[i].direction = directional_lights[i]->direction;
		container.directional_light[i].intensity = directional_lights[i]->diffuseIntensity;

		Vector3 light_pos = light_look_at + (-directional_lights[i]->direction * up_dist);
		container.directional_light[i].view_transform = XMMatrixTranspose(XMMatrixLookAtLH(light_pos.ToXMVECTOR(), light_look_at.ToXMVECTOR(), up_vector));
		container.directional_light[i].projection_transform = XMMatrixTranspose(XMMatrixOrthographicLH(1200, 1200, 10, 3000));
		//container.directional_light[i].projection_transform = XMMatrixTranspose(XMMatrixPerspectiveFovLH(XM_PIDIV4, 1, 7000, 20000));
	}
}

void ShaderResourceManager::InputMaterialData(ID3D11DeviceContext* device_context, Material* material)
{
	MaterialDataContainer& cont = material_data->GetContainer();

	cont.albedo = material->albedo;
	cont.shiness_multiplier = material->shiness_multiplier;
	cont.specular_multiplier = material->specular_multiplier;
	cont.metallic_multiplier = material->metallic_multiplier;
	cont.roughness_multiplier = material->roughness_multiplier;

	// set textures
	if (Texture* texture = material->GetDiffuseMap(); texture != nullptr && material->use_base_color_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_BASE_COLOR_MAP, 1, &sr_view);
	}
	else material->use_base_color_map = false;

	if (Texture* texture = material->GetNormalMap(); texture != nullptr && material->use_normal_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_NORMAL_MAP, 1, &sr_view);
	}
	else material->use_normal_map = false;

	if (Texture* texture = material->GetOpacityMap(); texture != nullptr && material->use_opacity_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_OPACITY_MAP, 1, &sr_view);
	}
	else material->use_opacity_map = false;

	if (Texture* texture = material->GetEmissiveMap(); texture != nullptr && material->use_emissive_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_EMISSIVE_MAP, 1, &sr_view);
	}
	else material->use_emissive_map = false;

	if (Texture* texture = material->GetAmbientOcclusionMap(); texture != nullptr && material->use_ambient_occlusion_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_AMBIENT_OCCLUSION_MAP, 1, &sr_view);
	}
	else material->use_ambient_occlusion_map = false;

	if (Texture* texture = material->GetSpecularMap(); texture != nullptr && material->use_specular_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_SPECULAR_MAP, 1, &sr_view);
	}
	else material->use_specular_map = false;

	if (Texture* texture = material->GetMetallicMap(); texture != nullptr && material->use_metallic_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_METALLIC_MAP, 1, &sr_view);
	}
	else material->use_metallic_map = false;

	if (Texture* texture = material->GetRoughnessMap(); texture != nullptr && material->use_roughness_map == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_ROUGHNESS_MAP, 1, &sr_view);
	}
	else material->use_roughness_map = false;

	if (Texture* texture = material->GetEnvironmentSpecularCubemap(); texture != nullptr && material->use_environment_specular_cubemap == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_ENVIRONMENT_SPECULAR_MAP, 1, &sr_view);
	}
	else material->use_environment_specular_cubemap = false;

	if (Texture* texture = material->GetIrradianceCubemap(); texture != nullptr && material->use_irradiance_cubemap == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_IRRADIANCE_MAP, 1, &sr_view);
	}
	else material->use_irradiance_cubemap = false;

	if (Texture* texture = material->GetBRDFLookupTable(); texture != nullptr && material->use_brdf_lookup_table == true)
	{
		ID3D11ShaderResourceView* sr_view = texture->GetShaderResourceView();
		device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_BRDF_LOOKUP_TABLE, 1, &sr_view);
	}
	else material->use_brdf_lookup_table = false;

	cont.use_base_color_map = material->use_base_color_map;
	cont.use_normal_map = material->use_normal_map;
	cont.use_opacity_map = material->use_opacity_map;
	cont.use_emissive_map = material->use_emissive_map;
	cont.use_ambient_occlusion_map = material->use_ambient_occlusion_map;
	cont.use_specular_map = material->use_specular_map;
	cont.use_metallic_map = material->use_metallic_map;
	cont.use_roughness_map = material->use_roughness_map;
	cont.use_environment_specular_cubemap = material->use_environment_specular_cubemap;
	cont.use_irradiance_cubemap = material->use_irradiance_cubemap;
	cont.use_brdf_lookup_table = material->use_brdf_lookup_table;
}

void ShaderResourceManager::InputBoneData(ID3D11DeviceContext* device_context, Mesh* mesh, Animator3D* animator)
{
	BoneDataContainer& cont = bone_data->GetContainer();

	std::vector<Bone*> bones = mesh->GetBoneVector();

	cont.bone_num = bones.size();
	if (animator == nullptr)
	{
		for (int i = 0; i < bones.size(); ++i)
		{
			if (i >= MAX_BONE_NUM) break;
			cont.bone_transform[i] = XMMatrixTranspose(bones[i]->inverseGlobalBindTransform * bones[i]->initialLocalTransformMatrix);
		}
	}
	else
	{
		std::vector<BoneTransform>& bone_transforms = animator->GetBoneTransforms();
		for (int i = 0; i < bones.size(); ++i)
		{
			if (i >= MAX_BONE_NUM) break;

			// DirectX는 행우선인데 HLSL은 열우선이라 또 전치해서 넣어줘야 한다
			cont.bone_transform[i] = XMMatrixTranspose(bones[i]->inverseGlobalBindTransform * bone_transforms[i].globalTransformMatrix);
		}
	}
}


//void ShaderResourceManager::SetBeginForwardRenderingSetting(ID3D11DeviceContext* device_context)
//{
//	Debug::Throw("Not implemented yet.");
//}
//
//void ShaderResourceManager::SetEndForwardRenderingSetting(ID3D11DeviceContext* device_context)
//{
//	Debug::Throw("Not implemented yet.");
//}









void ShaderResourceManager::CreateConstantBuffers(ID3D11Device* device)
{
	transform_data = new ShaderConstantData<TransformDataContainer>(device);
	light_data = new ShaderConstantData<LightDataContainer>(device);
	material_data = new ShaderConstantData<MaterialDataContainer>(device);
	bone_data = new ShaderConstantData<BoneDataContainer>(device);
}

void ShaderResourceManager::DeleteConstantBuffers()
{
	delete transform_data;
	delete light_data;
	delete material_data;
	delete bone_data;
}

void ShaderResourceManager::RegisterConstantBuffers(ID3D11DeviceContext* device_context)
{
	transform_data->BindData(device_context, BindingStage::Vertex, CBUFFER_VERTEX_SLOT_TRANSFORM);
	bone_data->BindData(device_context, BindingStage::Vertex, CBUFFER_VERTEX_SLOT_BONE);
	light_data->BindData(device_context, BindingStage::Vertex, CBUFFER_VERTEX_SLOT_LIGHT);

	light_data->BindData(device_context, BindingStage::Pixel, CBUFFER_PIXEL_SLOT_LIGHT);
	material_data->BindData(device_context, BindingStage::Pixel, CBUFFER_PIXEL_SLOT_MATERIAL);
	transform_data->BindData(device_context, BindingStage::Pixel, CBUFFER_PIXEL_SLOT_TRANSFORM);
}

void ShaderResourceManager::UpdateTransformBuffer(ID3D11DeviceContext* device_context)
{
	transform_data->Update(device_context);
}

void ShaderResourceManager::UpdateLightBuffer(ID3D11DeviceContext* device_context)
{
	light_data->Update(device_context);
}

void ShaderResourceManager::UpdateMaterialBuffer(ID3D11DeviceContext* device_context)
{
	material_data->Update(device_context);
}

void ShaderResourceManager::UpdateBoneBuffer(ID3D11DeviceContext* device_context)
{
	bone_data->Update(device_context);
}

void ShaderResourceManager::RegisterBillboardTexture(ID3D11DeviceContext* device_context, Texture* texture)
{
	device_context->PSSetShaderResources(TEXTURE_PIXEL_SLOT_BILLBOARD, 1, texture->GetShaderResourceViewAddress());
}

void ShaderResourceManager::SetShaderAndInputLayout(ID3D11DeviceContext* device_context, VertexShader* vs, PixelShader* ps)
{
	if (vs == nullptr)
	{
		device_context->VSSetShader(nullptr, nullptr, 0);
	}
	else
	{
		device_context->IASetInputLayout(vs->GetInputLayout());
		device_context->VSSetShader(vs->GetShader(), nullptr, 0);
	}
	if (ps == nullptr)
	{
		device_context->PSSetShader(nullptr, nullptr, 0);
	}
	else
	{
		device_context->PSSetShader(ps->GetShader(), nullptr, 0);
	}
}

void ShaderResourceManager::SetVertexData(ID3D11DeviceContext* device_context, IMesh* mesh)
{
	device_context->IASetVertexBuffers(0, 1, mesh->GetVertexBufferAddress(), mesh->GetVertexBufferStride(), mesh->GetVertexBufferOffset());
	device_context->IASetIndexBuffer(mesh->GetIndexBuffer(), DEFAULT_VERTEX_INDEX_FORMAT, 0);
}

void ShaderResourceManager::SetDefaultViewport(ID3D11DeviceContext* device_context)
{
	device_context->RSSetViewports(1, &default_viewport);
}

void ShaderResourceManager::SetShadowMapViewport(ID3D11DeviceContext* device_context)
{
	device_context->RSSetViewports(1, &shadow_map_viewport);
}

ID3D11ShaderResourceView* ShaderResourceManager::_DEBUG_GET_GBUFFER(int index)
{
#ifdef _DEBUG
	return deferred_rendering_texture->GetShaderResourceView(index);
#endif
	return nullptr;
}

ID3D11ShaderResourceView* ShaderResourceManager::_DEBUG_GET_SHADOWMAP(int index)
{
#ifdef _DEBUG
	return shadow_map_texture->GetShaderResourceView(index);
#endif
	return nullptr;
}


DOGE_NAMESPACE_END