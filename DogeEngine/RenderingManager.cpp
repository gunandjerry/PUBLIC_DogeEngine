#include "RenderingManager.h"
#include "DebugManager.h"
#include "ResourceManager.h"
#include "ImGUIFramework.h"

#include "RenderingStateManager.h"
#include "ShaderResourceManager.h"
#include "GeometryShader.h"

#include "BoneDataContainer.h"
#include "LightDataContainer.h"
#include "MaterialDataContainer.h"
#include "TransformDataContainer.h"

#include "Matrix.h"

#include "Camera.h"
#include "Object.h"
#include "Transform.h"
#include "Animator3D.h"
#include "MeshRenderer.h"
#include "ParticleSystem.h"
#include "Light.h"
#include "Billboard.h"

#include "Mesh.h"
#include "Particle.h"

DOGE_NAMESPACE_BEGIN

RenderingManager::RenderingManager(SizeF buffer_size, HWND window_handle)
{
	InitializeDirect3D(buffer_size, window_handle);
	InitializeDirectWrite();
	InitializeDirectXTK();
	InitializeImGui(window_handle);
	// InitializeSkybox(); // ResourceManager 후 초기화해야 해서 CreateCore에서

	rendering_state_manager = new RenderingStateManager(device, device_context);
	shader_resource_manager = new ShaderResourceManager(swap_chain, device, device_context, buffer_size);
}
RenderingManager::~RenderingManager()
{
	SafeRelease(&device);
	SafeRelease(&device_context);
	SafeRelease(&swap_chain);

	SafeRelease(&dw_font_set_builder);
	SafeRelease(&dw_factory);

	delete rendering_state_manager;
	delete shader_resource_manager;
}

void RenderingManager::InitializeDirect3D(SizeF buffer_size, HWND window_handle)
{
	HRESULT hr = S_OK;

	uint device_flag{ 0 };
#ifdef _DEBUG
	device_flag |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	uint driver_type_candidates_num = ARRAYSIZE(settings.initializing.d3d_driver_type_candidates);
	uint feature_level_candidates_num = ARRAYSIZE(settings.initializing.d3d_feature_level_candidates);

	DXGI_SWAP_CHAIN_DESC swap_chain_desc{};
	swap_chain_desc.BufferCount = 1; // 더블 버퍼링
	swap_chain_desc.BufferDesc.Width = (UINT)buffer_size.width;
	swap_chain_desc.BufferDesc.Height = (UINT)buffer_size.height;
	swap_chain_desc.BufferDesc.Format = settings.initializing.default_dxgi_texture_format;
	swap_chain_desc.BufferDesc.RefreshRate.Numerator = 60;
	swap_chain_desc.BufferDesc.RefreshRate.Denominator = 1;
	swap_chain_desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swap_chain_desc.OutputWindow = window_handle;
	swap_chain_desc.SampleDesc.Count = 1;
	swap_chain_desc.SampleDesc.Quality = 0;
	swap_chain_desc.Windowed = TRUE;

	for (int i = 0; i < driver_type_candidates_num; ++i)
	{
		D3D_DRIVER_TYPE driver_type = settings.initializing.d3d_driver_type_candidates[i];

		hr = D3D11CreateDeviceAndSwapChain(
			nullptr,
			driver_type,
			nullptr,
			device_flag,
			settings.initializing.d3d_feature_level_candidates,
			feature_level_candidates_num,
			D3D11_SDK_VERSION,
			&swap_chain_desc,
			&swap_chain,
			&device,
			&settings.d3d_feature_level,
			&device_context
		);

		if (SUCCEEDED(hr)) break;
	}

	if (FAILED(hr)) Debug::LogError("Failed to create device and swap chain.");
}

void RenderingManager::InitializeDirectWrite()
{
	// DirectWrite1 -> 윈도우 7
	// DirectWrite5 이상 -> 윈도우 10 이상

	DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,
						__uuidof(IDWriteFactory3), reinterpret_cast<IUnknown**>(&dw_factory));
	// instance.dwFactory.As(&instance.dwFactory5);

	dw_factory->CreateFontSetBuilder(&dw_font_set_builder);
}

void RenderingManager::InitializeDirectXTK()
{
	dtk_primitive_batch = std::make_unique<PrimitiveBatch<VertexPositionColor>>(device_context);
	dtk_basic_effect = std::make_unique<BasicEffect>(device);
	dtk_basic_effect->SetVertexColorEnabled(true);

	void const* shader_byte{ nullptr };
	size_t length{};
	dtk_basic_effect->GetVertexShaderBytecode(&shader_byte, &length);
	device->CreateInputLayout(VertexPositionColor::InputElements, VertexPositionColor::InputElementCount, shader_byte, length, dtk_primitive_input_layout.GetAddressOf());

	dtk_common_state = std::make_unique<CommonStates>(device);
}

void RenderingManager::InitializeImGui(HWND window_handle)
{
	// ImGUI
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	ImGui::StyleColorsDark();
	ImGui_ImplWin32_Init(window_handle);
	ImGui_ImplDX11_Init(device, device_context);
}

void RenderingManager::InitializeSkybox()
{
	// use default skybox resource
	settings.skybox_texture = ResourceManager::GetDefaultSkyboxTexture();
	auto shaders = ResourceManager::GetBuiltInShader_Skybox();
	settings.skybox_vertex_shader = shaders.first;
	settings.skybox_pixel_shader = shaders.second;
	settings.skybox_mesh = ResourceManager::GetSkyboxMesh();
	shader_resource_manager->SetSkyboxTexture(device_context, settings.skybox_texture);
}



void RenderingManager::DrawScene(Camera* camera, std::vector<Object*>&& objects)
{
	// enabled 상태의 오브젝트 벡터가 전달됨.

	// 구버전 렌더링 패스
	// 1. 렌더 타겟 등 클리어
	// 3. 카메라 뷰, 투영 트랜스폼 데이터 갱신
	// 4. 오브젝트 월드 트랜스폼 데이터 갱신 / transformdata UpdateResource
	// 5. 쉐도우 맵 베이킹
	// 6. GBuffer 베이킹
	// 7. 쉐도우 맵, GBuffer ShaderResourceView로 등록
	// 8. Stage3
	// 2. 스카이박스 드로우
	// 3. 최종 출력물 드로우

	_DEBUG_CULLED_OBJECT_NUM = 0;
	shader_resource_manager->ClearTextures(device_context, Color{ 0.25f, 0.25f, 0.25f, 1.0f });
	shader_resource_manager->InputCameraTransformData(device_context, camera);
	// 오브젝트가 하나도 없을 때도 카메라 행렬은 갱신되어야 하니까 업데이트 한 번 해줘야 됨.
	shader_resource_manager->UpdateTransformBuffer(device_context);

	

	// 오브젝트 중점 - 카메라 거리 기준 정렬 : Z-Test 활용
	std::sort(objects.begin(), objects.end(), [&camera](Object* a, Object* b)->bool
			  {
					float distFromCam_a = (a->transform->GetPosition() - camera->GetTransform()->GetPosition()).MagnitudeSquare();
					float distFromCam_b = (b->transform->GetPosition() - camera->GetTransform()->GetPosition()).MagnitudeSquare();

					if (distFromCam_a == distFromCam_b)
					{
						if (a->GetDrawingPriority() == b->GetDrawingPriority())
						{
							return (a->GetUID() < b->GetUID());
						}
						else
						{
							return a->GetDrawingPriority() < b->GetDrawingPriority();
						}
					}
					else
					{
						return distFromCam_a > distFromCam_b;
					}
			  });



	// (1) 오브젝트 레이어, (2) 메쉬 유무, (3) 투명함 유무 따라 구분
	// Light 컴포넌트는 따로 처리
	std::vector<Object*> object_layer; object_layer.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> object_layer_mesh; object_layer_mesh.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> object_layer_mesh_opaque; object_layer_mesh_opaque.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> object_layer_mesh_transparent; object_layer_mesh_transparent.reserve(objects.size());
	std::vector<std::pair<Object*, ParticleSystem*>> object_particle;

	std::vector<Object*> ui_layer; ui_layer.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> ui_layer_mesh; ui_layer_mesh.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> ui_layer_mesh_opaque; ui_layer_mesh_opaque.reserve(objects.size());
	std::vector<std::pair<Object*, MeshRenderer*>> ui_layer_mesh_transparent; ui_layer_mesh_transparent.reserve(objects.size());
	std::vector<std::pair<Object*, ParticleSystem*>> ui_particle;

	std::vector<Light*> directional_lights;
	for (Object* obj : objects)
	{
		std::vector<Light*> _lights = obj->GetComponents<Light>();
		for (Light* light : _lights)
		{
			if (light->enable == false) continue;
			if (light->lightType == LightType::Directional) directional_lights.push_back(light);
		}

		ObjectLayer layer = obj->GetObjectLayer();
		if (layer == ObjectLayer::Object)
		{
			object_layer.push_back(obj);

			ParticleSystem* ps = obj->GetComponent<ParticleSystem>();
			if (ps != nullptr && ps->enable == true) object_particle.push_back(std::pair<Object*, ParticleSystem*>(obj, ps));

			MeshRenderer* mr = obj->GetComponent<MeshRenderer>();
			if (mr == nullptr || mr->enable == false || mr->mesh == nullptr || mr->material == nullptr) continue;

			if (settings.use_frustum_culling && IsInFrustum(obj, mr) == false)
			{
				++_DEBUG_CULLED_OBJECT_NUM;
				continue;
			}

			object_layer_mesh.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			// 유니티6처럼 그냥 플래그로 구분할까?
			if (mr->material->albedo.a < 1.0f - FLOAT_EPSILON || mr->material->GetOpacityMap() != nullptr)
			{
				object_layer_mesh_transparent.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			}
			else
			{
				object_layer_mesh_opaque.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			}
		}
		else if (layer == ObjectLayer::UI)
		{
			ui_layer.push_back(obj);

			ParticleSystem* ps = obj->GetComponent<ParticleSystem>();
			if (ps != nullptr && ps->enable == true) object_particle.push_back(std::pair<Object*, ParticleSystem*>(obj, ps));

			MeshRenderer* mr = obj->GetComponent<MeshRenderer>();

			if (mr == nullptr || mr->enable == false || mr->mesh == nullptr || mr->material == nullptr) continue;

			// UI에 대한 절두체 컬링은 필요하지 않다. 아마도.
			ui_layer_mesh.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			if (mr->material->albedo.a <= 1.0f - FLOAT_EPSILON || mr->material->GetOpacityMap() != nullptr)
			{
				ui_layer_mesh_transparent.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			}
			else
			{
				ui_layer_mesh_opaque.push_back(std::pair<Object*, MeshRenderer*>(obj, mr));
			}
		}
	}


	// 1. 오브젝트 레이어 메쉬 그리기

	// 1.1. 쉐도우 맵 베이킹
	// 현재로서는 반투명 오브젝트의 그림자 농도를 처리할 수 없다.
	shader_resource_manager->SimpleRendering_Stage0_ResetBinding(device_context);

	shader_resource_manager->InputLightData(directional_lights, camera);

	rendering_state_manager->TurnOffAlphaBlend(device_context);

	DrawShadowMap(directional_lights, object_layer_mesh);

	// 1.2. GBuffer 채우기
	shader_resource_manager->SimpleRendering_Stage2_BakingGBuffer(device_context);

	DrawGBuffer(object_layer_mesh_opaque);

	// 1.3. 디퍼드 렌더링 최종 결과물 출력
	shader_resource_manager->SimpleRendering_Stage3_FinalDeferredRendering(device_context);
	
	if (settings.use_skybox)
	{
		// 최종 출력 타겟에 스카이박스를 먼저 그린다. GBuffer에서 알파 0.0으로 된 부분은 discard되므로 이 타이밍에 그리면 됨.
		DrawSkybox();
	}
	DrawDeferredFinal();

	// 1.4. 반투명 오브젝트 그리기
	rendering_state_manager->TurnOnAlphaBlend(device_context);
	shader_resource_manager->SimpleRendering_Stage4_ForwardRendering(device_context);
	
	DrawForward(object_layer_mesh_transparent);

	// 1.5. 파티클 그리기
	DrawParticle(object_particle);

	// 1.6. 오브젝트 Draw() 함수 호출 ~ 일반적으로 디버깅용
	for (auto obj : object_layer)
	{
		obj->Draw();
	}

	// 2. UI 메쉬 그리기
	// UI는 전부 포워드
	DrawUI(ui_layer_mesh_opaque, ui_layer_mesh_transparent);

	// 2.1. UI 파티클...?
	// DrawParticle(ui_particle);

	// 2.2. UI Draw() 호출
	for (auto obj : ui_layer)
	{
		obj->Draw();
	}
}

bool RenderingManager::IsInFrustum(Object* obj, MeshRenderer* mRenderer)
{
	// 메쉬에 있는 aabb는 정점에 대한 바운딩 박스
	// 이걸 스케일링, 회전된 오브젝트에 맞는 바운딩 박스로 고친다.
	if (mRenderer->mesh == nullptr) return false;

	BoundingOrientedBox obb;
	BoundingOrientedBox::CreateFromBoundingBox(obb, mRenderer->mesh->GetBoundingBox());
	obb.Transform(obb, obj->transform->GetWorldTransformMatrix());

	// 컨테이너에 담긴 행렬은 HLSL로 전달되기 위해 이미 열우선 행렬로 전치된 상태이므로, 다시 전치해야 한다.
	TransformDataContainer& tc = shader_resource_manager->GetTransformDataContainer();
	XMMATRIX inv_view = XMMatrixTranspose(tc.inverse_view_transform);
	XMMATRIX proj = XMMatrixTranspose(tc.projection_transform);

	BoundingFrustum frustum;
	BoundingFrustum::CreateFromMatrix(frustum, proj);
	frustum.Transform(frustum, inv_view);

	ContainmentType containment = frustum.Contains(obb);
	if (containment == ContainmentType::CONTAINS || containment == ContainmentType::INTERSECTS)
	{
		return true;
	}
	else if (containment == ContainmentType::DISJOINT)
	{
		return false;
	}

	return true;
}

void RenderingManager::DrawShadowMap(std::vector<Light*>& directional_lights, std::vector<std::pair<Object*, MeshRenderer*>>& meshes)
{
	auto sp = ResourceManager::GetBuiltInShader_Shadow();
	shader_resource_manager->SetShaderAndInputLayout(device_context, sp.first, nullptr);

	for (int i = 0; i < directional_lights.size(); ++i)
	{
		shader_resource_manager->SimpleRendering_Stage1_BakingShadowMap(device_context, i);

		LightDataContainer& container = shader_resource_manager->GetLightDataContainer();
		container.shadow_mapping_directional_light_index = i;

		shader_resource_manager->UpdateLightBuffer(device_context);

		for (auto iter = meshes.rbegin(); iter != meshes.rend(); ++iter) // 불투명한 오브젝트는 카메라와 가까운 것부터 그려서 z-buffering을 최대한 활용
		{
			auto& p = (*iter);
			DrawMesh(p.first->transform, p.second, p.first->GetComponent<Animator3D>(), true);
		}
	}
}

void RenderingManager::DrawSkybox()
{
	rendering_state_manager->TurnOffDepthTest(device_context);

	shader_resource_manager->SetShaderAndInputLayout(device_context, settings.skybox_vertex_shader, settings.skybox_pixel_shader);
	shader_resource_manager->SetVertexData(device_context, settings.skybox_mesh);

	device_context->DrawIndexed(settings.skybox_mesh->GetIndicesSize(), 0, 0);

	rendering_state_manager->TurnOnDepthTest(device_context);
}

void RenderingManager::DrawMesh(Transform* transform, MeshRenderer* mesh_renderer, Animator3D* animator, bool is_shadow_mapping)
{
	// 전달된 오브젝트는 메쉬와 마테리얼이 존재함이 보장됨.
	Material* material = mesh_renderer->material;
	Mesh* mesh = mesh_renderer->mesh;

	shader_resource_manager->InputObjectTransformData(device_context, transform);
	shader_resource_manager->UpdateTransformBuffer(device_context);

	if (is_shadow_mapping == false)
	{
		shader_resource_manager->InputMaterialData(device_context, material);
		shader_resource_manager->UpdateMaterialBuffer(device_context);
	}

	shader_resource_manager->InputBoneData(device_context, mesh, animator);
	shader_resource_manager->UpdateBoneBuffer(device_context);

	shader_resource_manager->SetVertexData(device_context, mesh);

	device_context->DrawIndexed(mesh->GetIndicesSize(), 0, 0);
}

void RenderingManager::DrawGBuffer(std::vector<std::pair<class Object*, class MeshRenderer*>>& meshes)
{
	auto sp = ResourceManager::GetBuiltInShader_DeferredPBR();
	shader_resource_manager->SetShaderAndInputLayout(device_context, sp.first, sp.second);

	for (auto iter = meshes.rbegin(); iter != meshes.rend(); ++iter) // 불투명한 오브젝트는 카메라와 가까운 것부터 그려서 z-buffering을 최대한 활용
	{
		auto& p = (*iter);
		DrawMesh(p.first->transform, p.second, p.first->GetComponent<Animator3D>());
	}
}

void RenderingManager::DrawDeferredFinal()
{
	auto p = ResourceManager::GetBuiltInShader_DeferredFinal();
	auto* mesh = ResourceManager::GetScreenWrappingMesh();

	shader_resource_manager->SetShaderAndInputLayout(device_context, p.first, p.second);
	shader_resource_manager->SetVertexData(device_context, mesh);

	device_context->DrawIndexed(mesh->GetIndicesSize(), 0, 0);
}

void RenderingManager::DrawForward(std::vector<std::pair<Object*, MeshRenderer*>>& meshes)
{
	auto p = ResourceManager::GetBuiltInShader_ForwardPBR();
	shader_resource_manager->SetShaderAndInputLayout(device_context, p.first, p.second);

	for (auto iter = meshes.begin(); iter != meshes.end(); ++iter) // 투명한 오브젝트는 카메라로부터 먼 것부터. 다만 이걸론 겹쳐있거나 모양이 기괴한 Concave 메쉬의 알파 블렌딩은 불가능하다.
	{
		auto& p = (*iter);
		DrawMesh(p.first->transform, p.second, p.first->GetComponent<Animator3D>());
	}
}

void RenderingManager::DrawParticle(std::vector<std::pair<class Object*, class ParticleSystem*>>& particles)
{
	auto t = ResourceManager::GetBuiltInShader_Particle();
	VertexShader* vs = std::get<0>(t);
	GeometryShader* gs = std::get<1>(t);
	PixelShader* ps = std::get<2>(t);

	device_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);

	device_context->IASetInputLayout(vs->GetInputLayout());
	device_context->VSSetShader(vs->GetShader(), nullptr, 0);

	device_context->GSSetShader(gs->GetShader(), nullptr, 0);

	device_context->PSSetShader(ps->GetShader(), nullptr, 0);

	for (auto& p : particles)
	{
		Texture* particle_texture = p.second->GetParticleTexture();
		ID3D11ShaderResourceView* sr_view = particle_texture->GetShaderResourceView();
		device_context->PSSetShaderResources(21, 1, &sr_view);

		shader_resource_manager->InputObjectTransformData(device_context, p.first->transform);
		shader_resource_manager->UpdateTransformBuffer(device_context);

		Particle* particle = p.second->GetParticle();
		device_context->IASetVertexBuffers(0, 1, particle->GetVertexBufferAddress(), particle->GetVertexBufferStride(), particle->GetVertexBufferOffset());

		device_context->Draw(particle->GetVertexNum(), 0);
	}

	device_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	device_context->GSSetShader(nullptr, nullptr, 0);
}

void RenderingManager::DrawUI(std::vector<std::pair<Object*, MeshRenderer*>>& opaque, std::vector<std::pair<Object*, MeshRenderer*>>& transparent)
{
	auto p = ResourceManager::GetBuiltInShader_UIForward();
	shader_resource_manager->SetShaderAndInputLayout(device_context, p.first, p.second);

	for (auto iter = opaque.rbegin(); iter != opaque.rend(); ++iter)
	{
		auto& p = (*iter);
		DrawMesh(p.first->transform, p.second, p.first->GetComponent<Animator3D>());
	}

	for (auto iter = transparent.begin(); iter != transparent.end(); ++iter)
	{
		auto& p = (*iter);
		DrawMesh(p.first->transform, p.second, p.first->GetComponent<Animator3D>());
	}
}

void RenderingManager::FlipDC(float elapsed_time)
{
	if (settings.window_occluded && swap_chain->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED)
	{
		return;
	}

	HRESULT result;
	if (settings.use_vsync)
	{
		result = swap_chain->Present(1, 0);
	}
	else
	{
		settings.elapsed_time_from_last_flip += elapsed_time;
		if (settings.elapsed_time_from_last_flip >= settings.flip_buffer_interval)
		{
			settings.elapsed_time_from_last_flip = 0.0f;
			result = swap_chain->Present(0, 0);
		}
	}
	settings.window_occluded = (result == DXGI_STATUS_OCCLUDED);
}

void RenderingManager::SetSkyboxTexture(Texture* texture)
{
	settings.skybox_texture = texture;
	shader_resource_manager->SetSkyboxTexture(device_context, settings.skybox_texture);
}

void RenderingManager::RenderBillboard(Billboard* billboard)
{
	auto p = ResourceManager::GetBuiltInShader_Billboard();
	shader_resource_manager->SetShaderAndInputLayout(device_context, p.first, p.second);

	TransformDataContainer& container = shader_resource_manager->GetTransformDataContainer();

	Vector3 scale = billboard->scale;
	Vector3 position = billboard->position;

	XMMATRIX sMat = XMMatrixScalingFromVector(XMLoadFloat3(&scale));
	XMMATRIX tMat = XMMatrixTranslationFromVector(XMLoadFloat3(&position));

	container.world_transform = XMMatrixTranspose(sMat * tMat);
	container.inverse_world_transform = XMMatrixInverse(nullptr, container.world_transform);

	shader_resource_manager->UpdateTransformBuffer(device_context);

	shader_resource_manager->RegisterBillboardTexture(device_context, billboard->texture);
	shader_resource_manager->SetVertexData(device_context, billboard->mesh);

	device_context->DrawIndexed(billboard->mesh->GetIndicesSize(), 0, 0);
}


void RenderingManager::OnWindowSizeUpdate(SizeF new_size, bool is_updated_on_fullscreen)
{
	shader_resource_manager->ChangeDefaultViewportSize(new_size.width, new_size.height);

	// 풀스크린 상태에서 해상도가 바뀌면 모니터 전체에 그려지긴 하는데 정작 상호작용은 텍스쳐 크기만큼만 일어나는 버그?가 발생하므로, 풀스크린을 풀었다 다시 설정해야 한다.
	if (is_updated_on_fullscreen)
	{
		swap_chain->SetFullscreenState(false, nullptr);
		shader_resource_manager->ChangeTextureSize(swap_chain, device, new_size);
		if (Camera* camera = Camera::GetMainCamera(); camera != nullptr)
		{
			camera->SetSize(new_size);
		}
		swap_chain->SetFullscreenState(true, nullptr);
	}
	else
	{
		shader_resource_manager->ChangeTextureSize(swap_chain, device, new_size);
		if (Camera* camera = Camera::GetMainCamera(); camera != nullptr)
		{
			camera->SetSize(new_size);
		}
	}
}

bool RenderingManager::GetFullscreenState()
{
	BOOL is_fullscreen;
	swap_chain->GetFullscreenState(&is_fullscreen, nullptr);
	return (bool)is_fullscreen;
}

void RenderingManager::ReadyForDrawGizmo()
{
	auto& cont = shader_resource_manager->GetTransformDataContainer();
	cont.world_transform = XMMatrixIdentity();
	shader_resource_manager->UpdateTransformBuffer(device_context);

	auto p = Resource::GetBuiltInShader_Gizmo();
	shader_resource_manager->SetShaderAndInputLayout(device_context, p.first, p.second);
}

void RenderingManager::FinishDrawGizmo()
{
	device_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}


DOGE_NAMESPACE_END