#pragma once
#include <vector>
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "DirectXFramework.h"
#include "WinAPIFramework.h"
#include "RenderingManagerSettings.h"
#include "Size.h"

// Memo
// 1. 렌더링 매니저가 담당하는 업무
//	(1) DirectX 디바이스의 관리
//	(2) 렌더링 패스의 동작 ~ 코어에 의해 렌더링에 필요한 자원들 넘겨받음
// 2. 디퍼드 렌더링 + 알파 블렌딩?
//	(1) 디퍼드 렌더링으로 그리고, 뎁스맵 있으니까, 반투명 오브젝트의 픽셀 뎁스값이 더 가까울 때만 알파블렌딩을 킨 상태로 그린다?
//	(2) (12-25) 일단 정상작동이 우선이니 알파블렌딩 허용하지 않는 걸로
// 3. 마테리얼마다 셰이더를 선택할 수 있도록 해야 함. 그래서 마테리얼이 정점셰이더랑 픽셀셰이더 포인터를 가지게 한 거고.
//	물론 불투명 오브젝트의 마테리얼은 디퍼드 렌더링 셰이더 중에서, 반투명 오브젝트의 마테리얼은 포워드 렌더링 셰이더 중에서만
//	고를 수 있음. 이건 드로우 패스에서 각자 텍스쳐에 그려지는 순간이 고정되어 있기 때문에 어쩔 수 없다.
//	예컨대 UI 오브젝트는 빛의 영향을 일반적으론 안 받으니까, 그냥 베이스 컬러를 그대로 그리는 디퍼드 렌더링 셰이더가 필요함.

// Todo
// 1. 상수 버퍼에 데이터 넣고 업데이트하는 방식이 DrawScene 안에서 중구난방으로 혼용되는데 통일좀 하자. 원칙 세우고 그 원칙대로만 호출하도록 해야 함.
// 2. 현재 반투명 오브젝트의 포워드 렌더링이 구현되지 않아서 DrawScene에서 마테리얼에 오파시티 맵이 있을 경우 반투명 오브젝트로 추가하는 부분이 주석처리 되어있음.

DOGE_NAMESPACE_BEGIN

class RenderingManager
{
	friend class Core;


	RenderingManagerSettings settings;

	// Direct3D
	ID3D11Device* device{ nullptr };
	ID3D11DeviceContext* device_context{ nullptr };
	//IDXGIDevice* dxgi_device{ nullptr }; // 필요함?
	IDXGISwapChain* swap_chain{ nullptr };

	// DirectWrite
	IDWriteFactory3* dw_factory{ nullptr };
	IDWriteFontSetBuilder* dw_font_set_builder{ nullptr };

	// DirectTK PrimitiveBatch
	std::unique_ptr<PrimitiveBatch<VertexPositionColor>> dtk_primitive_batch;
	std::unique_ptr<BasicEffect> dtk_basic_effect; // 쓸 일 없는 듯?
	std::unique_ptr<CommonStates> dtk_common_state; // 쓸 일 없는 듯?
	ComPtr<ID3D11InputLayout> dtk_primitive_input_layout; // 쓸 일 없는 듯?

	class RenderingStateManager* rendering_state_manager{ nullptr };
	class ShaderResourceManager* shader_resource_manager{ nullptr };
	
public:
	RenderingManager(SizeF buffer_size, HWND window_handle);
	~RenderingManager();
private:
	void InitializeDirect3D(SizeF buffer_size, HWND window_handle);
	void InitializeDirectWrite();
	void InitializeDirectXTK();
	void InitializeImGui(HWND window_handle);
	void InitializeSkybox();



public:
	void DrawScene(class Camera* camera, std::vector<class Object*>&& objects);
private:
	bool IsInFrustum(class Object* obj, class MeshRenderer* mRenderer);
	void DrawShadowMap(std::vector<class Light*>& directional_lights, std::vector<std::pair<class Object*, class MeshRenderer*>>& meshes);
	void DrawMesh(class Transform* transform, class MeshRenderer* mesh_renderer, class Animator3D* animator, bool is_shadow_mapping = false);
	void DrawGBuffer(std::vector<std::pair<class Object*, class MeshRenderer*>>& meshes);
	void DrawSkybox();
	void DrawDeferredFinal();
	void DrawForward(std::vector<std::pair<class Object*, class MeshRenderer*>>& meshes);
	void DrawParticle(std::vector<std::pair<class Object*, class ParticleSystem*>>& particles);
	void DrawUI(std::vector<std::pair<Object*, MeshRenderer*>>& opaque, std::vector<std::pair<Object*, MeshRenderer*>>& transparent);
public:
	void FlipDC(float elapsed_time);



public:
	void SetSkyboxTexture(class Texture* texture);
	// 테스트용... 빌보드 렌더링 세팅 / 그리기 분리
	void RenderBillboard(class Billboard* billboard);



public:
	void OnWindowSizeUpdate(SizeF new_size, bool is_updated_on_fullscreen);
	


public:
	bool GetFullscreenState();



	// DXTK
public:
	void ReadyForDrawGizmo();
	void FinishDrawGizmo();
	PrimitiveBatch<VertexPositionColor>* GetPrimitiveBatch() { return dtk_primitive_batch.get(); }
	BasicEffect* GetBasicEffect() { return dtk_basic_effect.get(); }




	// 임시
	// 렌더링 매니저로부터 분리하는 것이 좋을 듯
public:
	IDWriteFontSetBuilder* GetFontSetBuilder() { return dw_font_set_builder; }
	IDWriteFactory3* GetDirectWriteFactory() { return dw_factory; }
	ID3D11Device* GetDevice() { return device; }
	ID3D11DeviceContext* GetDeviceContext() { return device_context; }
	class RenderingStateManager* GetRenderingStateManager() { return rendering_state_manager; }
	class ShaderResourceManager* GetShaderResourceManager() { return shader_resource_manager; }



	uint _DEBUG_CULLED_OBJECT_NUM{ 0 };
};

DOGE_NAMESPACE_END