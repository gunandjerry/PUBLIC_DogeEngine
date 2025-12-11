#pragma once
#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "Size.h"
#include "Color.h"

#include "ShaderTexture2D.h"
#include "ShaderTexture2DArray.h"

#include "BoneDataContainer.h"
#include "LightDataContainer.h"
#include "MaterialDataContainer.h"
#include "TransformDataContainer.h"
#include "ShaderConstantData.h"

// Memo
// 1. 셰이더 리소스를 편하게 관리해주는 역할 ~ 어디까지나 편의성 클래스임.
// 2. 기본적으로 외부에서 편하게 쓸 수 있게 알아서 조정해줘야 함.
// 3. 슬롯 번호가 불연속적이면 성능이 떨어진다고 함??
// 4. Input~Data류 함수들은 RenderingManager가 가지고 있는 게 맞지만, Update~Buffer류 함수와 쌍으로 두는게 훨씬 직관적이고 편해서 여기서 정의했음.

// Suggestion
// 1. 알파값을 어떻게 다루어야 할까? 알파값은 알베도 알파, Opacity 맵에 의한 알파값이 발생할 수 있다.
//	가장 쉬운 방법은 G버퍼 하나를 Albedo * BaseColor 맵으로 사용하는 것이다. 여기서 알파 블렌딩을 켠 상태로 작업하면 알파값을 표현할 수 있다.
//	하지만 알베도와 베이스컬러를 하나로 합치면서 표현력이 떨어지고, 빛도 단순히 픽셀의 컬러값에 대해 연산이 이루어지므로 투명도에 비해 훨씬 쨍한 반사가 이루어지며 부자연스러울 것이다.
//	두 번째 방법은 우선 반투명 정점이 존재하지 않는 오브젝트들만 모아 따로 디퍼드 렌더링을 수행하고, 그 위에서 깊이 버퍼와 깊이값을 비교하며 반투명 오브젝트를 그려내는 것이다.
//	이 방법은 포워드 렌더링의 라이팅 연산을 사용할 수 있으므로 더 자연스럽다. 알베도와 베이스컬러를 구분하는 것도 가능하다.
//	하지만 어떻게 반투명 정점이 존재하는 오브젝트를 구분할 것인가? Albedo.a값과 Opacity 맵의 존재 유무에 따라 패스를 나눌까?
//	-> 결론 : 일반적인 방법은 불투명 메쉬 디퍼드 렌더링 -> 반투명 메쉬 포워드 렌더링. 이걸 구현해보자. 일단은 Albedo.a값과 Opacity 맵의 존재 유무로 구분한다.
//		유니티같은 경우엔 유니티6부터 그냥 Opacity Object, Transparent Object로 플래그를 설정해서 처리한다.

DOGE_NAMESPACE_BEGIN

class ShaderResourceManager
{
	static constexpr uint TEXTURE_PIXEL_SLOT_BASE_COLOR_MAP{ 0 };
	static constexpr uint TEXTURE_PIXEL_SLOT_NORMAL_MAP{ 1 };
	static constexpr uint TEXTURE_PIXEL_SLOT_OPACITY_MAP{ 2 };
	static constexpr uint TEXTURE_PIXEL_SLOT_EMISSIVE_MAP{ 3 };
	static constexpr uint TEXTURE_PIXEL_SLOT_AMBIENT_OCCLUSION_MAP{ 4 };
	static constexpr uint TEXTURE_PIXEL_SLOT_SPECULAR_MAP{ 5 };
	static constexpr uint TEXTURE_PIXEL_SLOT_METALLIC_MAP{ 6 };
	static constexpr uint TEXTURE_PIXEL_SLOT_ROUGHNESS_MAP{ 7 };
	static constexpr uint TEXTURE_PIXEL_SLOT_ENVIRONMENT_SPECULAR_MAP{ 8 }; // TextureCube
	static constexpr uint TEXTURE_PIXEL_SLOT_IRRADIANCE_MAP{ 9 }; // TextureCube
	static constexpr uint TEXTURE_PIXEL_SLOT_BRDF_LOOKUP_TABLE{ 10 };
	static constexpr uint TEXTURE_PIXEL_SLOT_SHADOW_MAP{ 11 }; // Texture2DArray
	static constexpr uint TEXTURE_PIXEL_SLOT_DEPTH_MAP{ 12 };
	static constexpr uint TEXTURE_PIXEL_SLOT_SKYBOX{ 13 }; // TextureCube
	static constexpr uint TEXTURE_PIXEL_SLOT_DEFERRED_GBUFFER_START{ 14 }; // Texture2DArray

	static constexpr uint TEXTURE_PIXEL_SLOT_BILLBOARD{ 20 };
	static constexpr uint TEXTURE_PIXEL_SLOT_PARTICLE{ 21 };

	// 트랜스폼 버퍼는 정점, 픽셀 스테이지에서 모두 사용.
	static constexpr uint CBUFFER_VERTEX_SLOT_TRANSFORM{ 0 };
	static constexpr uint CBUFFER_VERTEX_SLOT_BONE{ 1 };
	static constexpr uint CBUFFER_VERTEX_SLOT_LIGHT{ 2 }; // 쉐도우맵핑할 때 필요
	static constexpr uint CBUFFER_PIXEL_SLOT_LIGHT{ 0 };
	static constexpr uint CBUFFER_PIXEL_SLOT_MATERIAL{ 1 };
	static constexpr uint CBUFFER_PIXEL_SLOT_TRANSFORM{ 2 }; // 이거 왜 필요하더라?

	static constexpr DXGI_FORMAT DEFAULT_VERTEX_INDEX_FORMAT{ DXGI_FORMAT_R32_UINT };



	// Main render target & Main depth stencil view
	// 스왑체인은 별도의 포맷을 사용하므로 따로 관리한다.
	ID3D11Texture2D* swap_chain_texture{ nullptr };
	ID3D11RenderTargetView* swap_chain_rtv{ nullptr };
	ShaderTexture2D* main_depth_stencil_texture{ nullptr };
	D3D11_VIEWPORT default_viewport;

	// for Deferred rendering
	/* <24-12-24> 6개
	0 - worldPos xyz / 1 - baseColor rgb, alpha
	2 - albedo rgb, metallic / 3 - normal xyz, roughness
	4 - envSpecular rgb, brdfLookUp x / 5 - irradiance rgb, brdfLookUp y*/
	ShaderTexture2DArray* deferred_rendering_texture{ nullptr };

	// for Shadow mapping
	ShaderTexture2DArray* shadow_map_texture{ nullptr };
	SizeF shadow_map_size{ SHADOW_MAP_SIZE, SHADOW_MAP_SIZE };
	D3D11_VIEWPORT shadow_map_viewport;


	// Constant buffers
	ShaderConstantData<TransformDataContainer>* transform_data;
	ShaderConstantData<BoneDataContainer>* bone_data;
	ShaderConstantData<LightDataContainer>* light_data;
	ShaderConstantData<MaterialDataContainer>* material_data;



public:
	ShaderResourceManager(IDXGISwapChain* swap_chain, ID3D11Device* device, ID3D11DeviceContext* device_context, SizeF init_texture_size);
	~ShaderResourceManager();



	// Textures
private:
	void CreateSwapChainTexture(IDXGISwapChain* swap_chain, ID3D11Device* device);
	void CreateMainDepthStencilTexture(ID3D11Device* device, uint width, uint height);
	void CreateDeferredGBufferTextures(ID3D11Device* device, uint width, uint height);
	void CreateShadowMapTexture(ID3D11Device* device);
	void ReleaseSwapChainTexture();
	void ReleaseMainDepthStencilTexture();
	void ReleaseDeferredGBufferTexture();
	void ReleaseShadowMapTexture();
public:
	void ChangeDefaultViewportSize(float width, float height);
	void ChangeTextureSize(IDXGISwapChain* swap_chain, ID3D11Device* device, SizeF new_size);
	void ClearTextures(ID3D11DeviceContext* device_context, Color color = Color{ 1.f, 1.f, 1.f, 1.f });
	void SetSkyboxTexture(ID3D11DeviceContext* device_context, class Texture* texture);
	
	void SimpleRendering_Stage0_ResetBinding(ID3D11DeviceContext* device_context);
	void SimpleRendering_Stage1_BakingShadowMap(ID3D11DeviceContext* device_context, int shadow_map_index);
	void SimpleRendering_Stage2_BakingGBuffer(ID3D11DeviceContext* device_context);
	void SimpleRendering_Stage3_FinalDeferredRendering(ID3D11DeviceContext* device_context);
	void SimpleRendering_Stage4_ForwardRendering(ID3D11DeviceContext* device_context);
	//void SetBeginForwardRenderingSetting(ID3D11DeviceContext* device_context);
	//void SetEndForwardRenderingSetting(ID3D11DeviceContext* device_context);




	// Data Containers
private:
	void CreateConstantBuffers(ID3D11Device* device);
	void DeleteConstantBuffers();
	void RegisterConstantBuffers(ID3D11DeviceContext* device_context);
public:
	TransformDataContainer& GetTransformDataContainer() { return transform_data->GetContainer(); }
	LightDataContainer& GetLightDataContainer() { return light_data->GetContainer(); }
	MaterialDataContainer& GetMaterialDataContainer() { return material_data->GetContainer(); }
	BoneDataContainer& GetBoneDataContainer() { return bone_data->GetContainer(); }

	void InputCameraTransformData(ID3D11DeviceContext* device_context, class Camera* camera);
	void InputObjectTransformData(ID3D11DeviceContext* device_context, class Transform* transform, bool input_inverse_matrix = true);
	void InputLightData(std::vector<class Light*>& directional_lights, class Camera* camera);
	void InputMaterialData(ID3D11DeviceContext* device_context, class Material* material);
	void InputBoneData(ID3D11DeviceContext* device_context, class Mesh* mesh, class Animator3D* animator);

	void UpdateTransformBuffer(ID3D11DeviceContext* device_context);
	void UpdateLightBuffer(ID3D11DeviceContext* device_context);
	void UpdateMaterialBuffer(ID3D11DeviceContext* device_context);
	void UpdateBoneBuffer(ID3D11DeviceContext* device_context);

	void RegisterBillboardTexture(ID3D11DeviceContext* device_context, class Texture* texture);




	// Shader
public:
	void SetShaderAndInputLayout(ID3D11DeviceContext* device_context, class VertexShader* vs, class PixelShader* ps);
	void SetVertexData(ID3D11DeviceContext* device_context, class IMesh* mesh);





	// ETC
public:
	void SetDefaultViewport(ID3D11DeviceContext* device_context);
	void SetShadowMapViewport(ID3D11DeviceContext* device_context);


	ID3D11ShaderResourceView* _DEBUG_GET_GBUFFER(int index);
	ID3D11ShaderResourceView* _DEBUG_GET_SHADOWMAP(int index);
};

DOGE_NAMESPACE_END