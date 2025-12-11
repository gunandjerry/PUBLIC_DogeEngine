#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "DogeDefines.h"
#include "AssimpFramework.h"
#include "FMODFramework.h"

#include "ResourceBank.h"

#include "Mesh.h"
#include "Material.h"
#include "PhysicsMaterial.h"
#include "Animation3D.h"
#include "Texture.h"
#include "VertexShader.h"
#include "GeometryShader.h"
#include "PixelShader.h"
#include "CustomFont.h"

#include "SkyboxMesh.h"
#include "BillboardMesh.h"


// Todo
// 1. FBX 로드 함수 수정
//	(1) 플래그로 fbx 내 어떤 리소스 로드할 것인지 결정
//	(2) 오브젝트가 아닌 프리팹 형태로 저장


DOGE_NAMESPACE_BEGIN

class ResourceManager
{
	friend class Core;

	static constexpr char DEFAULT_TEXTURE_WHITE_KEY[] = "$default_texture_white_key$";
	static constexpr char DEFAULT_TEXTURE_BLACK_KEY[] = "$default_texture_black_key$";

	static constexpr char DEFAULT_PHYSICS_MATERIAL_KEY[] = "$default_physics_material_key$";

	static constexpr char SKYBOX_TEXTURE_KEY[] = "$default_skybox_texture_key$";

	static constexpr char FBX_LOAD_DIFFUSE_MAP_ADDITIONAL_KEY[] = "$_diffuse_map_key";
	static constexpr char FBX_LOAD_NORMAL_MAP_ADDITIONAL_KEY[] = "$_normal_map_key";
	static constexpr char FBX_LOAD_OPACITY_MAP_ADDITIONAL_KEY[] = "$_opacity_map_key";
	static constexpr char FBX_LOAD_EMISSIVE_MAP_ADDITIONAL_KEY[] = "$_emissive_map_key";
	static constexpr char FBX_LOAD_AMBIENT_OCCLUSION_MAP_ADDITIONAL_KEY[] = "$_ambient_occlusion_map_key";
	static constexpr char FBX_LOAD_SPECULAR_MAP_ADDITIONAL_KEY[] = "$_specular_map_key";
	static constexpr char FBX_LOAD_METALLIC_ADDITIONAL_KEY[] = "$_metallic_map_key";
	static constexpr char FBX_LOAD_ROUGHNESS_ADDITIONAL_KEY[] = "$_roughness_map_key";

	static constexpr char FBX_LOAD_MESH_ADDITIONAL_KEY[] = "$_mesh_key"; // + numbering
	static constexpr char FBX_LOAD_MATERIAL_ADDITIONAL_KEY[] = "$_material_key"; // + numbering
	static constexpr char FBX_LOAD_ANIMATION_ADDITIONAL_KEY[] = "$_animation_key"; // + numbering


	static constexpr char DEFERRED_PBR_VERTEX_SHADER_KEY[] = "$deferred_pbr_vertex_shader_key$";
	static constexpr char DEFERRED_PBR_PIXEL_SHADER_KEY[] = "$deferred_pbr_pixel_shader_key$";
	static constexpr char DEFERRED_FINAL_VERTEX_SHADER_KEY[] = "$deferred_final_vertex_shader_key$";
	static constexpr char DEFERRED_FINAL_PIXEL_SHADER_KEY[] = "$deferred_final_pixel_shader_key$";
	static constexpr char FORWARD_PBR_VERTEX_SHADER_KEY[] = "$forward_pbr_vertex_shader_key$";
	static constexpr char FORWARD_PBR_PIXEL_SHADER_KEY[] = "$forward_pbr_pixel_shader_key$";
	static constexpr char SHADOW_VERTEX_SHADER_KEY[] = "$shadow_map_vertex_shader_key$";
	static constexpr char SKYBOX_VERTEX_SHADER_KEY[] = "$skybox_vertex_shader_key$";
	static constexpr char SKYBOX_PIXEL_SHADER_KEY[] = "$skybox_pixel_shader_key$";
	static constexpr char BILLBOARD_VERTEX_SHADER_KEY[] = "$billboard_vertex_shader_key$";
	static constexpr char BILLBOARD_PIXEL_SHADER_KEY[] = "$billboard_pixel_shader_key$";
	static constexpr char GIZMO_VERTEX_SHADER_KEY[] = "$gizmo_vertex_shader_key$";
	static constexpr char GIZMO_PIXEL_SHADER_KEY[] = "$gizmo_pixel_shader_key$";
	static constexpr char UI_FORWARD_VERTEX_SHADER_KEY[] = "$ui_forward_vertex_shader_key$";
	static constexpr char UI_FORWARD_PIXEL_SHADER_KEY[] = "$ui_forward_pixel_shader_key$";
	static constexpr char PARTICLE_VERTEX_SHADER_KEY[] = "$particle_vertex_shader_key$";
	static constexpr char PARTICLE_GEOMETRY_SHADER_KEY[] = "$particle_geometry_shader_key$";
	static constexpr char PARTICLE_PIXEL_SHADER_KEY[] = "$particle_pixel_shader_key$";




	
	ResourceBank<Mesh>* mesh_bank;
	ResourceBank<Material>* material_bank;
	ResourceBank<Animation3D>* animation3d_bank;

	ResourceBank<PhysicsMaterial>* physics_material_bank;

	ResourceBank<Texture>* texture2d_bank;
	ResourceBank<VertexShader>* vertex_shader_bank;
	ResourceBank<GeometryShader>* geometry_shader_bank;
	ResourceBank<PixelShader>* pixel_shader_bank;

	ResourceBank<CustomFont>* custom_font_bank;
	ResourceBank<FMOD::Sound>* sound_bank;
	
	// unique... till now
	SkyboxMesh* skybox_mesh{ nullptr };
	BillboardMesh* billboard_mesh{ nullptr };
	BillboardMesh* screen_wrapping_mesh{ nullptr };
	


public:
	ResourceManager();
	~ResourceManager();
private:
	void CreateBuiltInResource();




public:
	// FBX 파일에서 모든 메쉬를 불러와 리소스 매니저에 등록하는 함수
	//static std::vector<Mesh*> LoadMeshesFromFBXFile(std::string key_base, std::wstring path);

	// 편의용 함수, FBX 파일에 포함된 모든 정보를 불러와 메쉬, 텍스쳐를 각각 등록하고, 메쉬 덩어리의 서열 구조에 따라 오브젝트와 마테리얼을 생성해 마테리얼을 입힌 오브젝트를 씬에 생성한 뒤, 최상위 오브젝트를 반환한다.
	static class Object* LoadFBXModel(std::string key_base, std::wstring path, bool load_resources_automatically = false);
private:
	static Texture* LoadTextureFromFBX(aiMaterial* aiMat, std::string key_base, std::string additonal_key, aiTextureType type, aiString& absolute_path, std::wstring base_path);
	static std::wstring ConvertAbsolutePathToRelativePath(std::wstring& basePath, aiString& absolutePath);
	static void MakeNodeMap(aiNode* root_node, std::unordered_map<std::string, aiNode*>& node_name_map, std::map<unsigned int, aiMatrix4x4>& mesh_index_map);
	static void MakeNodeMapRecursively(aiNode* node, std::unordered_map<std::string, aiNode*>& node_name_map, aiMatrix4x4 parent_matrix, std::map<unsigned int, aiMatrix4x4>& mesh_index_map);
public:


	static Mesh* AddMesh(std::string_view key);
	static void RemoveMesh(std::string_view key);
	static Mesh* GetMesh(std::string_view key);
	static SkyboxMesh* GetSkyboxMesh();
	static BillboardMesh* GetBillboardMesh();
	static BillboardMesh* GetScreenWrappingMesh();


	static Texture* AddTexture(std::string_view key, std::wstring_view path);
	static void RemoveTexture(std::string_view key);
	static Texture* GetTexture(std::string_view key);
	static Texture* GetDefaultTextureWhite();
	static Texture* GetDefaultTextureBlack();
	static Texture* GetDefaultSkyboxTexture();


	static Material* AddMaterial(std::string_view key);
	static void RemoveMaterial(std::string_view key);
	static Material* GetMaterial(std::string_view key);

	static PhysicsMaterial* AddPhysicsMaterial(std::string_view key);
	static void RemovePhysicsMaterial(std::string_view key);
	static PhysicsMaterial* GetPhysicsMaterial(std::string_view key);
	static PhysicsMaterial* GetDefaultPhysicsMaterial();

	static VertexShader* AddVertexShader(std::string_view key, std::wstring_view path, std::vector<D3D11_INPUT_ELEMENT_DESC>& inputDescs);
	static void RemoveVertexShader(std::string_view key);
	static VertexShader* GetVertexShader(std::string_view key);

	static GeometryShader* AddGeometryShader(std::string_view key, std::wstring_view path);
	static void RemoveGeometryShader(std::string_view key);
	static GeometryShader* GetGeometryShader(std::string_view key);

	static PixelShader* AddPixelShader(std::string_view key, std::wstring_view path);
	static void RemovePixelShader(std::string_view key);
	static PixelShader* GetPixelShader(std::string_view key);

	static CustomFont* AddFontByPath(std::string_view key, std::wstring_view path);
	static CustomFont* GetFont(std::string_view key);
	static void DeleteFont(std::string_view key);

	// 오디오를 경로로 저장하면 중복된 FMOD::Sound 객체를 생성해야 하기 때문에 Sound 객체로 저장함.
	static FMOD::Sound* AddSoundByPath(std::string_view key, std::wstring_view path);
	static FMOD::Sound* GetSound(std::string_view key);
	static void DeleteSound(std::string_view key);

	// 애니메이션 정보는 모델 파일에 같이 담겨 오기 때문에 외부에서 생성해서 전달하는 걸로
	static Animation3D* AddAnimation(std::string_view key);
	static Animation3D* GetAnimation(std::string_view key);
	static void DeleteAnimation(std::string_view key);





public:
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_Billboard();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_Gizmo();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_Shadow();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_Skybox();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_DeferredPBR();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_DeferredFinal();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_ForwardPBR();
	static std::pair<VertexShader*, PixelShader*> GetBuiltInShader_UIForward();
	static std::tuple<VertexShader*, GeometryShader*, PixelShader*> GetBuiltInShader_Particle();
};

DOGE_NAMESPACE_END

using Resource = DogeEngine::ResourceManager;