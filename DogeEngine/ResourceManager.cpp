#include <filesystem>
#include <string>
#include <map>
#include "ResourceManager.h"

#include "DogeDefines.h"
#include "DogeShaderDefines.h"
#include "Quaternion.h"

#include "Core.h"
#include "DebugManager.h"
#include "RenderingManager.h"
#include "MeshRenderer.h"
#include "Scene.h"
#include "Math.h"
#include "Transform.h"
#include "Vertex.h"
#include "Animator3D.h"

#include "SkyboxMesh.h"
#include "BillboardMesh.h"
#include "GizmoMesh.h"
#include "SkyboxVertex.h"
#include "BillboardVertex.h"
#include "GizmoVertex.h"

#include "SceneManager.h"
#include "Scene.h"
#include "Object.h"
#include "Bone.h"

#include "PhysicsManager.h"

#include "SoundManager.h"


DOGE_NAMESPACE_BEGIN

ResourceManager::ResourceManager()
{
	// Initailize Banks
	mesh_bank = new ResourceBank<Mesh>(false);
	material_bank = new ResourceBank<Material>(false);
	animation3d_bank = new ResourceBank<Animation3D>(false);
	physics_material_bank = new ResourceBank<PhysicsMaterial>(false);
	texture2d_bank = new ResourceBank<Texture>(false);
	vertex_shader_bank = new ResourceBank<VertexShader>(false);
	geometry_shader_bank = new ResourceBank<GeometryShader>(false);
	pixel_shader_bank = new ResourceBank<PixelShader>(false);
	custom_font_bank = new ResourceBank<CustomFont>(false);
	sound_bank = new ResourceBank<FMOD::Sound>(false, [](FMOD::Sound* sound) { sound->release(); });
}

ResourceManager::~ResourceManager()
{
	// banks
	delete mesh_bank;
	delete material_bank;
	delete physics_material_bank;
	delete animation3d_bank;
	delete texture2d_bank;
	delete vertex_shader_bank;
	delete geometry_shader_bank;
	delete pixel_shader_bank;
	delete custom_font_bank;
	delete sound_bank;

	// unique resources
	delete skybox_mesh;
	delete billboard_mesh;
	delete screen_wrapping_mesh;
}

void ResourceManager::CreateBuiltInResource()
{
	// Default Texture
	AddTexture(DEFAULT_TEXTURE_WHITE_KEY, DIR_BUILT_IN_ASSET_W("Texture/default_texture_white.dds"));
	AddTexture(DEFAULT_TEXTURE_BLACK_KEY, DIR_BUILT_IN_ASSET_W("Texture/default_texture_black.dds"));
	AddTexture(SKYBOX_TEXTURE_KEY, DIR_BUILT_IN_ASSET_W("Texture/Skybox/skybox.dds"));



	// Default Phycis Material
	PhysicsMaterial* pm = AddPhysicsMaterial(DEFAULT_PHYSICS_MATERIAL_KEY);
	pm->SetDynamicFriction(0.0f);
	pm->SetStaticFriction(0.0f);
	pm->SetBounciness(0.0f);


	// Default Mesh
	skybox_mesh = new SkyboxMesh;
	std::vector<SkyboxVertex>& skybox_vertices = skybox_mesh->GetVerticeVector();
	skybox_vertices = std::vector<SkyboxVertex>{
		{ Vector3(-1.0f,  -1.0f, -1.0f) },
		{ Vector3(-1.0f,  1.0f, -1.0f) },
		{ Vector3(1.0f, 1.0f, -1.0f) },
		{ Vector3(1.0f, -1.0f, -1.0f) },
		{ Vector3(-1.0f,  -1.0f,  1.0f) },
		{ Vector3(-1.0f,  1.0f,  1.0f) },
		{ Vector3(1.0f, 1.0f,  1.0f) },
		{ Vector3(1.0f, -1.0f,  1.0f) }
	};
	std::vector<DWORD>& skybox_indices = skybox_mesh->GetIndexVector();
	skybox_indices = std::vector<DWORD>{
		3, 2, 1, 3, 1, 0, // z-
		4, 5, 6, 4, 6, 7, // z+
		7, 6, 2, 7, 2, 3, // x+
		0, 1, 5, 0, 5, 4, // x-
		2, 6, 5, 2, 5, 1, // y+
		0, 4, 7, 0, 7, 3 // y-
	};
	skybox_mesh->CreateBuffer();

	billboard_mesh = new BillboardMesh;
	std::vector<BillboardVertex>& billboard_vertices = billboard_mesh->GetVerticeVector();
	billboard_vertices = std::vector<BillboardVertex>{
		{ Vector3{-0.5f, 0.5f, 0.0f}, Vector2{0, 0} },
		{ Vector3{0.5f, 0.5f, 0.0f}, Vector2{1, 0} },
		{ Vector3{0.5f, -0.5f, 0.0f}, Vector2{1, 1} },
		{ Vector3{-0.5f, -0.5f, 0.0f}, Vector2{0, 1} }
	};
	std::vector<DWORD>& billboard_indices = billboard_mesh->GetIndexVector();
	billboard_indices = std::vector<DWORD>{
		0, 1, 2,
		2, 3, 0
	};
	billboard_mesh->CreateBuffer();

	screen_wrapping_mesh = new BillboardMesh;
	std::vector<BillboardVertex>& screen_wrapping_vertices = screen_wrapping_mesh->GetVerticeVector();
	screen_wrapping_vertices = std::vector<BillboardVertex>{
		{ Vector3{-1.f, 1.f, 0.0f}, Vector2{0, 0} },
		{ Vector3{1.f, 1.f, 0.0f}, Vector2{1, 0} },
		{ Vector3{1.f, -1.f, 0.0f}, Vector2{1, 1} },
		{ Vector3{-1.f, -1.f, 0.0f}, Vector2{0, 1} }
	};
	std::vector<DWORD>& screen_wrapping_indices = screen_wrapping_mesh->GetIndexVector();
	screen_wrapping_indices = std::vector<DWORD>{
		0, 1, 2,
		0, 2, 3
	};
	screen_wrapping_mesh->CreateBuffer();





	// Default Shaders
	// Input Layout의 시맨틱은 완전히 동일해야 한다. Input Layout에선 SV_POSITION인데 HLSL에서 POSITION으로 받으면 에러.
	// 참고로 SV_POSITION은 PixelShader의 시스템 밸류 시맨틱으로, VS에선 SV_POSITION, POSITION 둘 중 아무거나 써도 된다.

	// Deferred rendering g-buffer & shadow mapping & forward rendering
	std::vector<D3D11_INPUT_ELEMENT_DESC> input_desc{
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA , 0 },
		{ "TEXCOORD", 1, DXGI_FORMAT_R32_UINT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA , 0 }
	};
	for (unsigned int i = 0; i < MAX_BONE_WEIGHT_NUM; ++i)
	{
		input_desc.push_back(D3D11_INPUT_ELEMENT_DESC{ "BLENDINDICES", i, DXGI_FORMAT_R32_UINT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 });
	}
	for (unsigned int i = 0; i < MAX_BONE_WEIGHT_NUM; ++i)
	{
		input_desc.push_back(D3D11_INPUT_ELEMENT_DESC{ "BLENDWEIGHT", i, DXGI_FORMAT_R32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 });
	}
	// 확장자(.hlsl, .cso)를 떼고 전달하면 생성할 때 디버그면 .hlsl, 릴리즈면 .cso로 처리한다.
	AddVertexShader(DEFERRED_PBR_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("DeferredPBRVertexShader"), input_desc);
	AddPixelShader(DEFERRED_PBR_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("DeferredPBRPixelShader"));
	// shadow mapping
	AddVertexShader(SHADOW_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ShadowVertexShadow"), input_desc);
	// forward rendering
	AddVertexShader(FORWARD_PBR_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ForwardPBRVertexShader"), input_desc);
	AddPixelShader(FORWARD_PBR_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ForwardPBRPixelShader"));



	// Final deferred rendering
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	AddVertexShader(DEFERRED_FINAL_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("DeferredFinalRenderingVertexShader"), input_desc);
	AddPixelShader(DEFERRED_FINAL_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("DeferredFinalRenderingPixelShader"));



	// gizmo shader
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
	AddVertexShader(GIZMO_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("GizmoVertexShader"), input_desc);
	AddPixelShader(GIZMO_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("GizmoPixelShader"));



	// skybox
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	AddVertexShader(SKYBOX_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("SkyboxVertexShader"), input_desc);
	AddPixelShader(SKYBOX_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("SkyboxPixelShader"));
	


	// billboard
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	AddVertexShader(BILLBOARD_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("BillboardVertexShader"), input_desc);
	AddPixelShader(BILLBOARD_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("BillboardPixelShader"));



	// ui
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA , 0 },
	};
	AddVertexShader(UI_FORWARD_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("UIRenderingVertexShader"), input_desc);
	AddPixelShader(UI_FORWARD_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("UIRenderingPixelShader"));



	// particle
	input_desc = {
		{ "SV_POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA , 0 },
	};
	AddVertexShader(PARTICLE_VERTEX_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ParticleVertexShader"), input_desc);
	AddGeometryShader(PARTICLE_GEOMETRY_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ParticleGeometryShader"));
	AddPixelShader(PARTICLE_PIXEL_SHADER_KEY, DIR_BUILT_IN_SHADER_W("ParticlePixelShader"));
}

Object* ResourceManager::LoadFBXModel(std::string key, std::wstring path, bool load_resources_automatically)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	if (std::filesystem::exists(path) == false)
	{
		Debug::LogError("Failed to find certain file.");
		return nullptr;
	}
	if (std::filesystem::path(path).extension().string() != ".fbx")
	{
		Debug::LogError("Unsupported extension.");
		return nullptr;
	}



	std::string fbxPath_a;
	fbxPath_a.assign(path.begin(), path.end());

	// Assimp Importer를 통해 임포트한 모든 데이터는 임포터가 죽으면서 같이 죽는다.
	Assimp::Importer importer;
	importer.SetPropertyBool(AI_CONFIG_IMPORT_FBX_PRESERVE_PIVOTS, 0);
	UINT importerFlag = aiProcess_Triangulate | aiProcess_GenNormals | aiProcess_GenUVCoords | aiProcess_CalcTangentSpace | aiProcess_ConvertToLeftHanded;
	//UINT importerFlag = aiProcess_Triangulate | aiProcess_ConvertToLeftHanded;
	const aiScene* scene = importer.ReadFile(fbxPath_a, importerFlag);



	aiNode* root_node = scene->mRootNode;
	std::unordered_map<std::string, aiNode*> node_name_map; // 본 매칭용
	std::map<unsigned int, aiMatrix4x4> mesh_index_map; // 메쉬 매칭용
	node_name_map.reserve(24);
	MakeNodeMap(root_node, node_name_map, mesh_index_map);


	
	if (scene == nullptr)
	{
		Debug::LogError("Failed to read fbx file.");
		return nullptr;
	}
	if (scene->HasMeshes() == false)
	{
		Debug::LogError("Failed to find any mesh data from fbx file.");
		return nullptr;
	}



	std::wstring basePath = std::filesystem::path(path).parent_path().wstring() + L"/";





	// Load Materials
	std::vector<Material*> fbx_materials;
	if (load_resources_automatically && scene->HasMaterials())
	{
		aiString absolutePath;
		aiMaterial* aiMat;

		for (int i = 0; i < scene->mNumMaterials; ++i)
		{
			std::string mat_key = std::format("{}{}{}", key, FBX_LOAD_MATERIAL_ADDITIONAL_KEY, i);
			Material* material = AddMaterial(mat_key);
			aiMat = scene->mMaterials[i];

			Texture* texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_DIFFUSE_MAP_ADDITIONAL_KEY, aiTextureType_DIFFUSE, absolutePath, basePath);
			if (texture == nullptr) texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_DIFFUSE_MAP_ADDITIONAL_KEY, aiTextureType_BASE_COLOR, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetBaseColorMap(texture);
				material->use_base_color_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_NORMAL_MAP_ADDITIONAL_KEY, aiTextureType_NORMALS, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetNormalMap(texture);
				material->use_normal_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_OPACITY_MAP_ADDITIONAL_KEY, aiTextureType_OPACITY, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetOpacityMap(texture);
				material->use_opacity_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_EMISSIVE_MAP_ADDITIONAL_KEY, aiTextureType_EMISSIVE, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetEmissiveMap(texture);
				material->use_emissive_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_AMBIENT_OCCLUSION_MAP_ADDITIONAL_KEY, aiTextureType_AMBIENT_OCCLUSION, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetAmbientOcclusionMap(texture);
				material->use_ambient_occlusion_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_SPECULAR_MAP_ADDITIONAL_KEY, aiTextureType_SPECULAR, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetSpecularMap(texture);
				material->use_specular_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_METALLIC_ADDITIONAL_KEY, aiTextureType_METALNESS, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetMetallicMap(texture);
				material->use_metallic_map = true;
			}

			texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_ROUGHNESS_ADDITIONAL_KEY, aiTextureType_SHININESS, absolutePath, basePath);
			if (texture == nullptr) texture = LoadTextureFromFBX(aiMat, key, FBX_LOAD_ROUGHNESS_ADDITIONAL_KEY, aiTextureType_DIFFUSE_ROUGHNESS, absolutePath, basePath);
			if (texture != nullptr)
			{
				material->SetRoughnessMap(texture);
				material->use_roughness_map = true;
			}


			fbx_materials.push_back(material);
		}
	}



	// Load Animations
	if (load_resources_automatically && scene->HasAnimations()) {
		for (int i = 0; i < scene->mNumAnimations; ++i) {
			aiAnimation* aiAnim = scene->mAnimations[i];
			std::string anim_key = std::format("{}{}{}", key, FBX_LOAD_ANIMATION_ADDITIONAL_KEY, i);
			Animation3D* anim = AddAnimation(anim_key);
			
			anim->name = aiAnim->mName.C_Str();
			anim->duration = static_cast<float>(aiAnim->mDuration);
			anim->ticksPerSecond = static_cast<float>(aiAnim->mTicksPerSecond);

			for (int j = 0; j < aiAnim->mNumChannels; ++j)
			{
				aiNodeAnim* channel = aiAnim->mChannels[j];
				Animation3D::Node* node = new Animation3D::Node;
				node->name = channel->mNodeName.C_Str();


				// position
				for (int idx = 0; idx < channel->mNumPositionKeys; ++idx)
				{
					Animation3D::KeyFrame keyFrame;
					keyFrame.time = static_cast<float>(channel->mPositionKeys[idx].mTime);
					keyFrame.position = {
						channel->mPositionKeys[idx].mValue.x,
						channel->mPositionKeys[idx].mValue.y,
						channel->mPositionKeys[idx].mValue.z
					};
					node->keyFrames.push_back(keyFrame);
				}

				// rotation
				for (int idx = 0; idx < channel->mNumRotationKeys; ++idx)
				{
					Animation3D::KeyFrame& keyFrame = node->keyFrames[idx];
					keyFrame.rotation = Quaternion {
						channel->mRotationKeys[idx].mValue.x,
						channel->mRotationKeys[idx].mValue.y,
						channel->mRotationKeys[idx].mValue.z,
						channel->mRotationKeys[idx].mValue.w
					};
				}

				// scale
				for (int idx = 0; idx < channel->mNumScalingKeys; ++idx)
				{
					Animation3D::KeyFrame& keyFrame = node->keyFrames[idx];
					keyFrame.scale = {
						channel->mScalingKeys[idx].mValue.x,
						channel->mScalingKeys[idx].mValue.y,
						channel->mScalingKeys[idx].mValue.z
					};
				}

				anim->nodes.push_back(node);
			}
		}
	}





	// Load Meshes
	// 최상위 메쉬를 들고 있는 오브젝트 / Sole Mesh Model이면 그냥 이 놈을 반환하고 끝나고, Multiple Mesh Model이면 이 놈의 자식들로 메쉬들이 추가된다.
	Scene* current_scene = Core::GetInstance().GetSceneManager().GetCurrentScene();
	Object* uppermost_object = current_scene->AddObject<Object>();
	Object* current_object{ nullptr };
	MeshRenderer* mRenderer{ nullptr };
	if (scene->mNumMeshes == 1)
	{
		current_object = uppermost_object;
		mRenderer = uppermost_object->AddComponent<MeshRenderer>();
	}
	else
	{
		current_object = current_scene->AddObject<Object>();
		mRenderer = current_object->AddComponent<MeshRenderer>();
		current_object->transform->SetParent(uppermost_object->transform);
	}

	for (int i = 0; i < scene->mNumMeshes; ++i)
	{
		if (i > 0)
		{
			current_object = current_scene->AddObject<Object>();
			mRenderer = current_object->AddComponent<MeshRenderer>();
			current_object->transform->SetParent(uppermost_object->transform);
		}
		aiMesh* aiMesh = scene->mMeshes[i];
		std::string mesh_key = std::format("{}{}{}", key, FBX_LOAD_MESH_ADDITIONAL_KEY, i);
		Mesh* mesh = AddMesh(mesh_key);
		mRenderer->mesh = mesh;



		aiMatrix4x4& node_world_transform_matrix = mesh_index_map[i];
		

		// vertices
		BoundingBox aabb;
		Vector3 min{ FLT_MAX, FLT_MAX, FLT_MAX };
		Vector3 max{ -FLT_MAX, -FLT_MAX, -FLT_MAX };
		std::vector<Vertex>& vertices = mesh->GetVerticeVector();
		for (unsigned int i = 0; i < aiMesh->mNumVertices; ++i)
		{
			Vertex vertex;
			aiVector3D ai_vertex = node_world_transform_matrix * aiMesh->mVertices[i];
			aiVector3D ai_normal = node_world_transform_matrix * aiMesh->mNormals[i];
			aiVector3D ai_tangent = node_world_transform_matrix * aiMesh->mTangents[i];
			aiVector3D ai_binormal = node_world_transform_matrix * aiMesh->mBitangents[i];


			vertex.position = *(reinterpret_cast<Vector3*>(&ai_vertex));

			// aabb bounding box
			min = Math::GetSmallerElement(min, vertex.position);
			max = Math::GetBiggerElement(max, vertex.position);

			if (aiMesh->HasNormals())
			{
				vertex.normal = *(reinterpret_cast<Vector3*>(&ai_normal));
			}

			if (aiMesh->HasTangentsAndBitangents())
			{
				vertex.tangent = *(reinterpret_cast<Vector3*>(&ai_tangent));
				vertex.binormal = *(reinterpret_cast<Vector3*>(&ai_binormal));
			}

			if (aiMesh->HasTextureCoords(0))
			{
				vertex.uv = { aiMesh->mTextureCoords[0][i].x, aiMesh->mTextureCoords[0][i].y };
			}
			else
			{
				vertex.uv = { 0.0f, 0.0f };
			}

			vertices.push_back(vertex);
		}
		BoundingBox::CreateFromPoints(mesh->GetBoundingBox(), min, max);



		// indices
		std::vector<DWORD>& indices = mesh->GetIndexVector();
		for (unsigned int i = 0; i < aiMesh->mNumFaces; ++i)
		{
			aiFace face = aiMesh->mFaces[i];
			for (unsigned int j = 0; j < face.mNumIndices; ++j)
			{
				indices.push_back(face.mIndices[j]);
			}
		}


		// bones
		// 본의 경우 인덱스가 아니라 이름으로 관리한다. 애니메이션 구조체에서도 이름으로 본을 찾아야 함.
		// 메쉬 덩어리가 나눠진 경우에도 모든 aiMesh의 mBones 값에는 동일한 것들이 들어있는 듯 함. 그럼 하나만 만들어서 공유해도 되지 않나?
		auto& bone_map = mesh->GetBoneMap();
		auto& bone_vector = mesh->GetBoneVector();
		auto& vetices = mesh->GetVerticeVector();
		aiBone** _aiBones = aiMesh->mBones;
		for (unsigned int boneIdx = 0; boneIdx < aiMesh->mNumBones; ++boneIdx)
		{
			aiBone* _aiBone = _aiBones[boneIdx];
			Bone* _bone = new Bone;
			_bone->name = _aiBone->mName.C_Str();
			_bone->boneIndex = boneIdx;

			_bone->SetOffsetMatrixFromAiMatrix(_aiBone->mOffsetMatrix);

			if (bone_map.find(_bone->name) != bone_map.end()) Debug::LogError("Unexpected Bone name duplication.");
			bone_map[_bone->name] = _bone;
			bone_vector.push_back(_bone);

			for (UINT j = 0; j < _aiBone->mNumWeights; ++j)
			{
				Vertex& vertex = vetices[_aiBone->mWeights[j].mVertexId];

				if (vertex.boneWeightsNum >= MAX_BONE_WEIGHT_NUM) continue;

				vertex.boneIndices[vertex.boneWeightsNum] = boneIdx;
				vertex.boneWeights[vertex.boneWeightsNum] = (float)_aiBone->mWeights[j].mWeight;
				++vertex.boneWeightsNum;
			}
		}
		// 다시 순회하며 부모, 자식 관계를 설정한다 ~ aiBone의 이름과 aiNode의 이름이 같음
		for (unsigned int boneIdx = 0; boneIdx < aiMesh->mNumBones; ++boneIdx)
		{
			aiBone* _aiBone = _aiBones[boneIdx];
			std::string _boneName = _aiBone->mName.C_Str();
			Bone* _bone = bone_map[_boneName];

			aiNode* mapped_node = node_name_map[_boneName];

			// 본의 초기 변환 행렬 (인간형이면 흔히 T-Pose라고 부르는 것)
			_bone->SetInitialLocalTransformMatrixFromAiMatrix(mapped_node->mTransformation);

			if (mapped_node->mParent != nullptr)
			{
				std::string parentName = mapped_node->mParent->mName.C_Str();
				if (bone_map.find(parentName) != bone_map.end())
				{
					_bone->parent = bone_map[parentName];
				}
			}
			for (int j = 0; j < mapped_node->mNumChildren; ++j)
			{
				std::string childName = mapped_node->mChildren[j]->mName.C_Str();
				if (bone_map.find(childName) != bone_map.end())
				{
					_bone->childs.push_back(bone_map[childName]);
				}
			}
		}

		// 본 가중치 정규화
		for (int i = 0; i < vetices.size(); ++i)
		{
			Vertex* _vertex = &vetices[i];
			if (_vertex->boneWeightsNum == 0) continue;

			float weightsSum = 0.0f;
			for (int j = 0; j < _vertex->boneWeightsNum; ++j)
			{
				weightsSum += _vertex->boneWeights[j];
			}

			float weightFactor = 1 / weightsSum;
			for (int j = 0; j < _vertex->boneWeightsNum; ++j)
			{
				_vertex->boneWeights[j] *= weightFactor;
			}
		}



		mesh->CreateBuffer();
		


		if (load_resources_automatically)
		{
			mRenderer->material = fbx_materials[aiMesh->mMaterialIndex];
		}
	}

	return uppermost_object;
}

Texture* ResourceManager::LoadTextureFromFBX(aiMaterial* aiMat, std::string key_base, std::string additonal_key, aiTextureType type, aiString& absolute_path, std::wstring base_path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	aiReturn hr = aiMat->GetTexture(type, 0, &absolute_path);
	if (hr == AI_FAILURE) return nullptr;

	std::wstring relativePath = ConvertAbsolutePathToRelativePath(base_path, absolute_path);

	if (std::filesystem::exists(relativePath) == false) return nullptr;

	std::string texture_key = std::format("{}{}", key_base, additonal_key);
	Texture* texture = AddTexture(texture_key, relativePath);

	return texture;
}

std::wstring ResourceManager::ConvertAbsolutePathToRelativePath(std::wstring& basePath, aiString& absolutePath)
{
	std::wstring result = basePath + std::filesystem::path(absolutePath.C_Str()).filename().wstring();
	return result;
}

void ResourceManager::MakeNodeMap(aiNode* root_node, std::unordered_map<std::string, aiNode*>& node_name_map, std::map<unsigned int, aiMatrix4x4>& mesh_index_map)
{
	aiMatrix4x4 identity{};
	MakeNodeMapRecursively(root_node, node_name_map, identity, mesh_index_map);
}

void ResourceManager::MakeNodeMapRecursively(aiNode* node, std::unordered_map<std::string, aiNode*>& node_name_map, aiMatrix4x4 parent_matrix, std::map<unsigned int, aiMatrix4x4>& mesh_index_map)
{
	node_name_map.insert(std::make_pair(node->mName.C_Str(), node));
	aiMatrix4x4 world_matrix = parent_matrix * node->mTransformation;

	for (int i = 0; i < node->mNumMeshes; ++i)
	{
		mesh_index_map.insert(std::make_pair(node->mMeshes[i], world_matrix));
	}

	for (int i = 0; i < node->mNumChildren; ++i)
	{
		MakeNodeMapRecursively(node->mChildren[i], node_name_map, world_matrix, mesh_index_map);
	}
}

Mesh* ResourceManager::AddMesh(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	Mesh* mesh = new Mesh;
	instance.mesh_bank->Insert(key, mesh);

	return mesh;
}

void ResourceManager::RemoveMesh(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();
	
	instance.mesh_bank->Delete(key);
}

Mesh* ResourceManager::GetMesh(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.mesh_bank->Get(key);
}

SkyboxMesh* ResourceManager::GetSkyboxMesh()
{
	return Core::GetInstance().GetResourceManager().skybox_mesh;
}

BillboardMesh* ResourceManager::GetBillboardMesh()
{
	return Core::GetInstance().GetResourceManager().billboard_mesh;
}

BillboardMesh* ResourceManager::GetScreenWrappingMesh()
{
	return Core::GetInstance().GetResourceManager().screen_wrapping_mesh;
}

Texture* ResourceManager::AddTexture(std::string_view key, std::wstring_view path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	ID3D11Device* device = Core::GetInstance().GetRenderingManager().GetDevice();

	Texture* tex = new Texture{ device, path };
	instance.texture2d_bank->Insert(key, tex);

	return tex;
}

void ResourceManager::RemoveTexture(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.texture2d_bank->Delete(key);
}

Texture* ResourceManager::GetTexture(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.texture2d_bank->Get(key);
}

Texture* ResourceManager::GetDefaultTextureWhite()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.texture2d_bank->Get(DEFAULT_TEXTURE_WHITE_KEY);
}
Texture* ResourceManager::GetDefaultTextureBlack()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.texture2d_bank->Get(DEFAULT_TEXTURE_BLACK_KEY);
}

Texture* ResourceManager::GetDefaultSkyboxTexture()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.texture2d_bank->Get(SKYBOX_TEXTURE_KEY);
}

Material* ResourceManager::AddMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	Material* material = new Material;
	instance.material_bank->Insert(key, material);
	
	return material;
}

void ResourceManager::RemoveMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.material_bank->Delete(key);
}

Material* ResourceManager::GetMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.material_bank->Get(key);
}

PhysicsMaterial* ResourceManager::AddPhysicsMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	PhysicsMaterial* pm = new PhysicsMaterial(Core::GetInstance().GetPhysicsManager().GetPhysics());
	instance.physics_material_bank->Insert(key, pm);

	return pm;
}

void ResourceManager::RemovePhysicsMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();
	instance.physics_material_bank->Delete(key);
}

PhysicsMaterial* ResourceManager::GetPhysicsMaterial(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();
	return instance.physics_material_bank->Get(key);
}

PhysicsMaterial* ResourceManager::GetDefaultPhysicsMaterial()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();
	return instance.physics_material_bank->Get(DEFAULT_PHYSICS_MATERIAL_KEY);
}











VertexShader* ResourceManager::AddVertexShader(std::string_view key, std::wstring_view path, std::vector<D3D11_INPUT_ELEMENT_DESC>& inputDescs)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* shader = new VertexShader(path, inputDescs);
	instance.vertex_shader_bank->Insert(key, shader);

	return shader;
}

void ResourceManager::RemoveVertexShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.vertex_shader_bank->Delete(key);
}

VertexShader* ResourceManager::GetVertexShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.vertex_shader_bank->Get(key);
}

GeometryShader* ResourceManager::AddGeometryShader(std::string_view key, std::wstring_view path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	GeometryShader* shader = new GeometryShader(path);
	instance.geometry_shader_bank->Insert(key, shader);

	return shader;
}

void ResourceManager::RemoveGeometryShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.geometry_shader_bank->Delete(key);
}

GeometryShader* ResourceManager::GetGeometryShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.geometry_shader_bank->Get(key);
}




PixelShader* ResourceManager::AddPixelShader(std::string_view key, std::wstring_view path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	PixelShader* shader = new PixelShader(path);
	instance.pixel_shader_bank->Insert(key, shader);

	return shader;
}

void ResourceManager::RemovePixelShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.pixel_shader_bank->Delete(key);
}

PixelShader* ResourceManager::GetPixelShader(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.pixel_shader_bank->Get(key);
}









//std::shared_ptr<AtlasImage> ResourceManager::AddAtlasImageByPath(std::string key, std::wstring path, int columnCount, int rowCount, float quality)
//{
//	ResourceManager& instance = GetInstance();
//
//	Assert(instance.atlases.find(key) == instance.atlases.end(), "중복된 키를 통해 리소스를 추가합니다.");
//
//	std::filesystem::path p(path.c_str());
//	Assert(std::filesystem::exists(p) != false, "존재하지 않는 파일을 리소스로 추가합니다.");
//
//	std::shared_ptr<AtlasImage> atlas(new AtlasImage());
//	atlas.get()->image = DG::ImageManager::GetD2DBitmapFromFile(path, quality);
//
//	SizeF imageSize = atlas.get()->image.Get()->GetSize();
//	float unitWidth = imageSize.width / columnCount;
//	float unitHeight = imageSize.height / rowCount;
//
//	for (int row = 0; row < rowCount; ++row)
//	{
//		for (int col = 0; col < columnCount; ++col)
//		{
//			RectF rect;
//			rect.left = (float)col * unitWidth;
//			rect.top = (float)row * unitHeight;
//			rect.right = rect.left + unitWidth;
//			rect.bottom = rect.top + unitHeight;
//			atlas.get()->rects.push_back(rect);
//		}
//	}
//
//	instance.atlases[key] = atlas;
//
//	return atlas;
//}
//
//std::shared_ptr<AtlasImage> ResourceManager::GetAtlasImage(std::string key)
//{
//	ResourceManager& instance = GetInstance();
//
//	if (instance.atlases.find(key) != instance.atlases.end())
//	{
//		return instance.atlases[key];
//	}
//	else
//	{
//		printf("리소스 매니저에서 이미지를 찾을 수 없음: %s\n", key.c_str());
//		Assert(false, "존재하지 않는 키");
//		return nullptr;
//	}
//}
//
//void ResourceManager::DeleteAtlasImage(std::string key)
//{
//	ResourceManager& instance = GetInstance();
//
//	if (instance.atlases.find(key) != instance.atlases.end())
//	{
//		//instance.atlases[key].reset();
//		instance.atlases.erase(key);
//	}
//}

//std::vector<ComPtr<ID2D1Bitmap>> ResourceManager::AddGIFImageByPath(std::string key, std::wstring path)
//{
//	ResourceManager& instance = GetInstance();
//
//	Assert(instance.gifs.find(key) == instance.gifs.end(), "중복된 키를 통해 리소스를 추가합니다.");
//
//	std::filesystem::path p(path.c_str());
//	Assert(std::filesystem::exists(p) != false, "존재하지 않는 파일을 리소스로 추가합니다.");
//
//	std::vector<ComPtr<ID2D1Bitmap>> imgs = DG::ImageManager::GetD2DBitmapsFromGIFFile(path);
//	instance.gifs[key] = imgs;
//
//	return imgs;
//}
//
//std::vector<ComPtr<ID2D1Bitmap>> ResourceManager::GetGIFImage(std::string key)
//{
//	ResourceManager& instance = GetInstance();
//
//	if (instance.gifs.find(key) != instance.gifs.end())
//	{
//		return instance.gifs[key];
//	}
//	else
//	{
//		printf("리소스 매니저에서 이미지를 찾을 수 없음: %s\n", key.c_str());
//		Assert(false, "존재하지 않는 키");
//		return {};
//	}
//}
//
//void ResourceManager::DeleteGIFImage(std::string key)
//{
//	ResourceManager& instance = GetInstance();
//
//	if (instance.gifs.find(key) != instance.gifs.end())
//	{
//		for (auto iter = instance.gifs[key].begin(); iter != instance.gifs[key].end(); ++iter)
//		{
//			(*iter).ReleaseAndGetAddressOf();
//		}
//		instance.gifs.erase(key);
//	}
//}

CustomFont* ResourceManager::AddFontByPath(std::string_view key, std::wstring_view path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	CustomFont* font = new CustomFont(path);
	instance.custom_font_bank->Insert(key, font);
	
	return font;
}

CustomFont* ResourceManager::GetFont(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.custom_font_bank->Get(key);
}

void ResourceManager::DeleteFont(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.custom_font_bank->Delete(key);
}


FMOD::Sound* ResourceManager::AddSoundByPath(std::string_view key, std::wstring_view path)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	FMOD::Sound* sound = Core::GetInstance().GetSoundManager().CreateSound(path);
	if (sound == nullptr)
	{
		Debug::LogError("Failed to create fmod sound.");
		return nullptr;
	}

	instance.sound_bank->Insert(key, sound);

	return sound;
}
FMOD::Sound* ResourceManager::GetSound(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.sound_bank->Get(key);
}
void ResourceManager::DeleteSound(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.sound_bank->Delete(key);
}




Animation3D* ResourceManager::AddAnimation(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	Animation3D* ani = new Animation3D;
	instance.animation3d_bank->Insert(key, ani);

	return ani;
}

Animation3D* ResourceManager::GetAnimation(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	return instance.animation3d_bank->Get(key);
}

void ResourceManager::DeleteAnimation(std::string_view key)
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	instance.animation3d_bank->Delete(key);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_Billboard()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(BILLBOARD_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(BILLBOARD_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_Gizmo()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(GIZMO_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(GIZMO_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_Shadow()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(SHADOW_VERTEX_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, nullptr);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_Skybox()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(SKYBOX_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(SKYBOX_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_DeferredPBR()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(DEFERRED_PBR_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(DEFERRED_PBR_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_DeferredFinal()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(DEFERRED_FINAL_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(DEFERRED_FINAL_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_ForwardPBR()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(FORWARD_PBR_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(FORWARD_PBR_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::pair<VertexShader*, PixelShader*> ResourceManager::GetBuiltInShader_UIForward()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(UI_FORWARD_VERTEX_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(UI_FORWARD_PIXEL_SHADER_KEY);

	return std::pair<VertexShader*, PixelShader*>(vs, ps);
}

std::tuple<VertexShader*, GeometryShader*, PixelShader*> ResourceManager::GetBuiltInShader_Particle()
{
	ResourceManager& instance = Core::GetInstance().GetResourceManager();

	VertexShader* vs = instance.vertex_shader_bank->Get(PARTICLE_VERTEX_SHADER_KEY);
	GeometryShader* gs = instance.geometry_shader_bank->Get(PARTICLE_GEOMETRY_SHADER_KEY);
	PixelShader* ps = instance.pixel_shader_bank->Get(PARTICLE_PIXEL_SHADER_KEY);

	return std::tuple<VertexShader*, GeometryShader*, PixelShader*>(vs, gs, ps);
}





DOGE_NAMESPACE_END

