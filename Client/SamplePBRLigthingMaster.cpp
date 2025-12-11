#include "SamplePBRLigthingMaster.h"


#include "../DogeEngine/ShaderResourceManager.h"
#include "../DogeEngine/PhysicsScene.h"

using namespace px;

ImGuizmo::OPERATION SamplePBRLightingMaster::operation = ImGuizmo::TRANSLATE;


void SamplePBRLightingMaster::Awake()
{
	// Camera
	model = Resource::LoadFBXModel("model", L"./Assets/PBR_Camera/Canon_AT-1.fbx", true);
	model->transform->SetScale(20, 20, 20);
	model->transform->SetPosition(0, 3, 5);

	Texture* mag_base = Resource::AddTexture("base", L"./Assets/PBR_Camera/#CAM0001_Textures_COL_4k.png");
	Texture* mag_metallic = Resource::AddTexture("metallic", L"./Assets/PBR_Camera/#CAM0001_Textures_METL_4k.png");
	Texture* mag_normal = Resource::AddTexture("normal", L"./Assets/PBR_Camera/#CAM0001_Textures_NRML_4k.png");
	Texture* mag_roughness = Resource::AddTexture("roughness", L"./Assets/PBR_Camera/#CAM0001_Textures_ROUGH_4k.png");
	Texture* mag_opac = Resource::AddTexture("opacity", L"./Assets/PBR_Camera/#CAM0001_Textures_OPAC_4k.png");
	
	Texture* env_spe = Resource::AddTexture("env_spe", L"./Assets/IBLSample/BakerSampleSpecularHDR.dds");
	Texture* irrad = Resource::AddTexture("irrad", L"./Assets/IBLSample/BakerSampleDiffuseHDR.dds");
	Texture* lookup_table = Resource::AddTexture("lookup_table", L"./Assets/IBLSample/BakerSampleBrdf.dds");

	auto childs = model->transform->GetChilds();
	for (int i = 0; i < childs.size(); ++i)
	{
		Material* mat = childs[i]->GetOwner()->GetComponent<MeshRenderer>()->material;
		mat->SetBaseColorMap(mag_base);
		mat->SetMetallicMap(mag_metallic);
		mat->SetNormalMap(mag_normal);
		mat->SetRoughnessMap(mag_roughness);
		mat->SetOpacityMap(mag_opac);
		mat->SetEnvironmentSpecularCubemap(env_spe);
		mat->SetIrradianceCubemap(irrad);
		mat->SetBRDFLookupTable(lookup_table);
		
		
		mat->use_base_color_map = true;
		mat->use_metallic_map = true;
		mat->use_normal_map = true;
		mat->use_roughness_map = true;
		mat->use_opacity_map = true;
		mat->use_environment_specular_cubemap = true;
		mat->use_irradiance_cubemap = true;
		mat->use_brdf_lookup_table = true;
	}







	//model = Resource::LoadFBXModel("smooth_ball", L"../Assets/smooth_sphere.fbx", false);
	//Material* mat = Resource::AddMaterial("SampleMat");
	//model->GetComponent<MeshRenderer>()->material = mat;

	////Texture* mag_base = Resource::AddTexture("base", L"../Assets/PBR_Camera/#CAM0001_Textures_COL_4k.png");
	////Texture* mag_metallic = Resource::AddTexture("metallic", L"../Assets/PBR_Camera/#CAM0001_Textures_METL_4k.png");
	////Texture* mag_normal = Resource::AddTexture("normal", L"../Assets/PBR_Camera/#CAM0001_Textures_NRML_4k.png");
	////Texture* mag_roughness = Resource::AddTexture("roughness", L"../Assets/PBR_Camera/#CAM0001_Textures_ROUGH_4k.png");
	////Texture* mag_opac = Resource::AddTexture("opacity", L"../Assets/PBR_Camera/#CAM0001_Textures_OPAC_4k.png");
	//Texture* env_spe = Resource::AddTexture("env_spe", L"../Assets/IBLSample/BakerSampleSpecularHDR.dds");
	//Texture* irrad = Resource::AddTexture("irrad", L"../Assets/IBLSample/BakerSampleDiffuseHDR.dds");
	//Texture* lookup_table = Resource::AddTexture("lookup_table", L"../Assets/IBLSample/BakerSampleBrdf.dds");

	////mat->SetBaseColorMap(mag_base);
	////mat->SetMetallicMap(mag_metallic);
	////mat->SetNormalMap(mag_normal);
	////mat->SetRoughnessMap(mag_roughness);
	////mat->SetOpacityMap(mag_opac);
	//mat->SetEnvironmentSpecularCubemap(env_spe);
	//mat->SetIrradianceCubemap(irrad);
	//mat->SetBRDFLookupTable(lookup_table);

	//mat->use_base_color_map = true;
	////mat->use_metallic_map = true;
	////mat->use_normal_map = true;
	////mat->use_roughness_map = true;
	////mat->use_opacity_map = true;
	//mat->use_environment_specular_cubemap = true;
	//mat->use_irradiance_cubemap = true;
	//mat->use_brdf_lookup_table = true;






	Material* sample_mat = Resource::AddMaterial("sample_mat");
	PhysicsMaterial* sample_pm = Resource::AddPhysicsMaterial("sample_pm");
	sample_pm->SetStaticFriction(0.3f);
	sample_pm->SetDynamicFriction(0.3f);
	sample_pm->SetBounciness(1.0f);


	// plane
	plane = Resource::LoadFBXModel("sample_box", L"./Assets/doge_box.fbx", true);
	MeshRenderer* planeRenderer = plane->GetComponent<MeshRenderer>();
	planeRenderer->material->SetEnvironmentSpecularCubemap(env_spe);
	planeRenderer->material->SetIrradianceCubemap(irrad);
	planeRenderer->material->SetBRDFLookupTable(lookup_table);
	planeRenderer->material->use_environment_specular_cubemap = true;
	planeRenderer->material->use_irradiance_cubemap = true;
	planeRenderer->material->use_brdf_lookup_table = true;
	plane->transform->SetScale(1.5f, 0.0005f, 1.5f);
	plane->transform->SetPosition(0, -2, 0);
	plane->AddComponent<BoxCollider>()->SetPhysicsMateiral(sample_pm);


	// Obstacles
	Box1 = AddObject<Object>();
	Box1->transform->SetPosition(5, 1, 10);
	Box1->transform->SetRotationEuler(-35, 0, 0);
	Box1->transform->SetScale(0.05f, 0.001f, 0.05f);
	MeshRenderer* tmr = Box1->AddComponent<MeshRenderer>();
	tmr->mesh = plane->GetComponent<MeshRenderer>()->mesh;
	tmr->material = Resource::GetMaterial("sample_mat");
	BoxCollider* tbc = Box1->AddComponent<BoxCollider>();
	tbc->SetPhysicsMateiral(Resource::GetPhysicsMaterial("sample_pm"));




	// ball
	ball = Resource::LoadFBXModel("sample_ball", L"./Assets/doge_ball.fbx", true);
	ball->transform->SetScale(0, 0, 0);


	// animated
	//animated = Resource::LoadFBXModel("animated", L"../Assets/Paladin/Paladin WProp J Nordstrom with sword and shield2.fbx", true);
	//animated->transform->SetPosition(-6, 3, 0);
	//animated->transform->SetScale(0.05f, 0.05f, 0.05f);
	//auto anim = Resource::AddAnimationsFromFBX("anim", L"../Assets/Paladin/Animations/sword and shield run.fbx");
	//for (auto c : animated->transform->GetChilds())
	//{
	//	auto animator = c->GetOwner()->AddComponent<Animator3D>();
	//	animator->SetAnimation(anim[0]);
	//	animator->isLoop = true;
	//	animator->Play();

	//	MeshRenderer* mRenderer = c->GetOwner()->GetComponent<MeshRenderer>();
	//	mRenderer->material->SetEnvironmentSpecularCubemap(env_spe);
	//	mRenderer->material->SetIrradianceCubemap(irrad);
	//	mRenderer->material->SetBRDFLookupTable(lookup_table);
	//	mRenderer->material->use_environment_specular_cubemap = true;
	//	mRenderer->material->use_irradiance_cubemap = true;
	//	mRenderer->material->use_brdf_lookup_table = true;
	//}






	light = AddComponent<Light>();
	light->direction = Vector3(-0.2, -1, 1);

	//Object* temp = AddObject<Object>();
	//light = AddComponent<Light>();
	//light->direction = Vector3(0, -1, -1);


	//Core::GetInstance().GetMainRenderer()->SetSkyboxTexture(env_spe);
	DogeEngine::Core::GetInstance().GetRenderingManager().SetSkyboxTexture(env_spe);





	// Sound test
	//auto* nyan_cat = Resource::AddSoundByPath("sample_sound", DIR_ASSET_W("Sound/nyannyan.mp3"));
	//audio_manager = AddComponent<AudioManager>();
	//audio_manager->Play("sample_sound", true);



	// Particle test
	//particle_system = AddComponent<ParticleSystem>();

	//auto* cc = model->AddComponent<CapsuleCollider>();
	//cc->SetSize(cc->GetBodyHeight() * 0.05f, cc->GetRadius() * 0.05f);
	//model->AddComponent<Rigidbody>();
	auto* pc = model->AddComponent<PlayerController>();
	pc->SetSize(0.05f, 0.05f);
}

void SamplePBRLightingMaster::Update()
{
	if (particle_system != nullptr)
	{
		particle_system->UpdateParticleBuffer(DogeEngine::Core::GetInstance().GetRenderingManager().GetDeviceContext(), DogeEngine::Core::GetInstance().GetPhysicsManager().GetCudaContextManager());
	}



	// PlayerController test
	PlayerController* pc = model->GetComponent<PlayerController>();
	float speed = 25;
	if (Input::IsPress(KeyCode::ArrowUp))
	{
		pc->Move({ 0, 0, speed });
	}
	else if (Input::IsPress(KeyCode::ArrowDown))
	{
		pc->Move({ 0, 0, -speed });
	}
	if (Input::IsPress(KeyCode::ArrowRight))
	{
		pc->Move({ speed, 0, 0 });
	}
	else if (Input::IsPress(KeyCode::ArrowLeft))
	{
		pc->Move({ -speed, 0, 0 });
	}
	if (Input::IsDown(KeyCode::Space))
	{
		pc->Jump(speed * 0.33f);
	}





	UpdateMaterial(model);
	UpdateMaterial(plane);
	//UpdateMaterial(animated);

	//UpdateAnimation(animated);

	if (Input::IsDown(KeyCode::Num1))
	{
		operation = ImGuizmo::OPERATION::TRANSLATE;
	}
	else if (Input::IsDown(KeyCode::Num2))
	{
		operation = ImGuizmo::OPERATION::ROTATE;
	}
	else if (Input::IsDown(KeyCode::Num3))
	{
		operation = ImGuizmo::OPERATION::SCALE;
	}



	// Deserialize Sample
	if (Input::IsDown(KeyCode::O))
	{
		std::ofstream out("sample.dat", std::ios::binary);
		{
			cereal::BinaryOutputArchive oArch(out);
			oArch(*model);
			out.close();
		}
	}
	else if (Input::IsDown(KeyCode::P))
	{
		std::ifstream in("sample.dat", std::ios::binary);
		{
			cereal::BinaryInputArchive iArch(in);
			iArch(*model);
			in.close();
		}
	}
	else if (Input::IsDown(KeyCode::L))
	{
		int num = Random::Range(1, 3);
		while (num--)
		{
			int type = Random::Range(0, 1);
			float z = Random::Range(-3.0f, 3.0f);
			float x = Random::Range(-3.0f, 3.0f);
			float y = Random::Range(30.0f, 50.0f);
			float ex = Random::Range(0.0f, 360.0f);
			float ey = Random::Range(0.0f, 360.0f);
			float ez = Random::Range(0.0f, 360.0f);

			if (type == 0)
			{
				Object* box = AddObject<Object>();
				box->transform->SetScale(0.02f, 0.02f, 0.02f);
				box->transform->SetPosition(x, y, z);
				box->transform->SetRotationEuler(ex, ey, ez);
				auto* mr = box->AddComponent<MeshRenderer>();
				mr->mesh = plane->GetComponent<MeshRenderer>()->mesh;
				mr->material = Resource::GetMaterial("sample_mat");
				box->AddComponent<Rigidbody>();
				BoxCollider* c = box->AddComponent<BoxCollider>();
				c->SetPhysicsMateiral(Resource::GetPhysicsMaterial("sample_pm"));

				dummies.push_back(box);
			}
			else if (type == 1)
			{
				Object* _ball = AddObject<Object>();
				_ball->transform->SetScale(0.020f, 0.020f, 0.020f);
				_ball->transform->SetPosition(x, y, z);
				_ball->transform->SetRotationEuler(ex, ey, ez);
				auto* mr = _ball->AddComponent<MeshRenderer>();
				mr->mesh = ball->GetComponent<MeshRenderer>()->mesh;
				mr->material = Resource::GetMaterial("sample_mat");
				_ball->AddComponent<Rigidbody>();
				SphereCollider* c = _ball->AddComponent<SphereCollider>();
				c->SetPhysicsMateiral(Resource::GetPhysicsMaterial("sample_pm"));
				float rad = c->GetRadius();
				c->SetSize(rad * 1.01f);

				dummies.push_back(_ball);
			}
		}
	}
	else if (Input::IsDown(KeyCode::M))
	{
		if (dummies.empty()) return;
		Object* obj = dummies.back();
		dummies.pop_back();
		obj->Kill();
	}
	else if (Input::IsDown(KeyCode::H))
	{
		Camera* cam = Camera::GetMainCamera();
		auto result = Physics::Raycast(cam->GetTransform()->GetPosition(), cam->GetTransform()->Forward());

		for (int i = 0; i < result.hits.size(); ++i)
		{
			printf("collision found: distance %lf\n", result.hits[i].distance);
		}
	}
	else if (Input::IsDown(KeyCode::Num7))
	{
		Window::SetWindowStyle(WindowStyle::BORDER);
		//static float ww = 600;
		//static float hh = 600;
		//Window::SetWindowSize(ww, hh);
	}
	else if (Input::IsDown(KeyCode::Num8))
	{
		Window::SetWindowStyle(WindowStyle::BORDERLESS);
		//static float ww = 1600;
		//static float hh = 600;
		//Window::SetWindowSize(ww, hh);
	}
	else if (Input::IsDown(KeyCode::Num9))
	{
		static float ww = 800;
		static float hh = 800;
		Window::SetWindowSize(ww, hh);
	}
	else if (Input::IsDown(KeyCode::Num0))
	{
		static float ww = 1600;
		static float hh = 800;
		Window::SetWindowSize(ww, hh);
		}
}




void XMMatrixToFloatArray(const XMMATRIX& mat, float* out)
{
	XMStoreFloat4x4(reinterpret_cast<XMFLOAT4X4*>(out), mat);
}
XMMATRIX FloatArrayToXMMatrix(const float* arr)
{
	return XMLoadFloat4x4(reinterpret_cast<const XMFLOAT4X4*>(arr));
}
void SamplePBRLightingMaster::LateUpdate()
{
	if (audio_manager == nullptr) return;

	if (pause_music == true) audio_manager->Pause();
	else if (pause_music == false) audio_manager->Resume();
	
	audio_manager->SetVolume(music_volume);
}

void SamplePBRLightingMaster::Draw()
{
	Collider* collider = model->GetComponent<Collider>();
	if (collider != nullptr) collider->DrawBounds();
	for (auto* dummy : dummies)
	{
		dummy->GetComponent<Collider>()->DrawBounds();
	}

	/*if (draw_bounding_box)
	{
		for (auto child : model->transform->GetChilds())
		{
			XMFLOAT3 extent = child->GetOwner()->GetComponent<MeshRenderer>()->mesh->aabb.Extents;
			XMFLOAT3 center = child->GetOwner()->GetComponent<MeshRenderer>()->mesh->aabb.Center;
			Gizmo::DrawBoundingBoxRotated(Vector3(center), extent.x, extent.z, extent.y, child->GetWorldTransformMatrix(), Color{0, 0, 1, 1});
			Gizmo::DrawBoundingBox(child->GetPosition(), child->GetScale(), child->GetRotation(), Vector3(center), extent.x, extent.z, extent.y, Color{ 1, 0, 0, 1 });
		}
		for (auto child : animated->transform->GetChilds())
		{
			XMFLOAT3 extent = child->GetOwner()->GetComponent<MeshRenderer>()->mesh->aabb.Extents;
			XMFLOAT3 center = child->GetOwner()->GetComponent<MeshRenderer>()->mesh->aabb.Center;
			Gizmo::DrawBoundingBoxRotated(Vector3(center), extent.x, extent.z, extent.y, child->GetWorldTransformMatrix(), Color{0, 0, 1, 1});
			Gizmo::DrawBoundingBox(child->GetPosition(), child->GetScale(), child->GetRotation(), Vector3(center), extent.x, extent.z, extent.y, Color{ 1, 0, 0, 1 });
		}

		XMFLOAT3 extent = plane->GetComponent<MeshRenderer>()->mesh->aabb.Extents;
		XMFLOAT3 center = plane->GetComponent<MeshRenderer>()->mesh->aabb.Center;
		Gizmo::DrawBoundingBoxRotated(Vector3(center), extent.x, extent.z, extent.y, plane->transform->GetWorldTransformMatrix(), Color{0, 0, 1, 1});
		Gizmo::DrawBoundingBox(plane->transform->GetPosition(), plane->transform->GetScale(), plane->transform->GetRotation(), Vector3(center), extent.x, extent.z, extent.y, Color{ 1, 0, 0, 1 });
	}*/











	// ImGui Sample
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	{
		ImGui::Begin("Hello, world!");
		Vector2 mousePos = Input::GetMousePositionRatio();
		ImGui::Text("Mouse ratio: %.2f x %.2f", mousePos.x, mousePos.y);
		mousePos = Input::GetMousePosition();
		ImGui::Text("Mouse pos: %.2f x %.2f", mousePos.x, mousePos.y);

		// sample imguizumo
		{
			ImGuizmo::SetOrthographic(false);
			ImGuizmo::SetDrawlist(ImGui::GetCurrentWindow()->DrawList);
			ImGuizmo::BeginFrame();
			SizeF window_size = DogeEngine::Core::GetInstance().GetWindowManager().GetMainWindowClientSize();
			ImGuizmo::SetRect(0, 0, window_size.width, window_size.height);

			float view[16], proj[16], trs[16];
			XMMatrixToFloatArray(Camera::GetMainCamera()->GetViewMatrix(), view);
			XMMatrixToFloatArray(Camera::GetMainCamera()->GetProjectionMatrix(), proj);
			XMMatrixToFloatArray(model->transform->GetWorldTransformMatrix(), trs);


			// 오브젝트 조작 기즈모
			ImGuizmo::Manipulate(view, proj, operation, ImGuizmo::WORLD, trs);
			//ImGuizmo::DrawGrid(view, proj, trs, 10.0f);
			//ImGuizmo::DrawCubes(view, proj, trs, 1);

			// 뷰 회전 큐브
			ImGuizmo::ViewManipulate(view, 128.0f, ImVec2(400, 500), ImVec2(128, 128), 0x10101010);

			//ImGuizmo::AllowAxisFlip(false); // 이건 무엇?

			if (ImGuizmo::IsUsing())
			{
				if (operation == ImGuizmo::OPERATION::TRANSLATE)
				{
					XMMATRIX _trs = FloatArrayToXMMatrix(trs);
					XMVECTOR scale;
					XMVECTOR rotation;
					XMVECTOR position;
					XMMatrixDecompose(&scale, &rotation, &position, _trs);

					XMFLOAT3 _position;
					XMStoreFloat3(&_position, position);

					model->transform->SetPosition(_position);
				}
				else if (operation == ImGuizmo::OPERATION::ROTATE)
				{
					XMMATRIX _trs = FloatArrayToXMMatrix(trs);
					XMVECTOR scale;
					XMVECTOR rotation;
					XMVECTOR position;
					XMMatrixDecompose(&scale, &rotation, &position, _trs);

					XMFLOAT4 _rotation;
					XMStoreFloat4(&_rotation, rotation);

					model->transform->SetRotation(_rotation);
				}
				else if (operation == ImGuizmo::OPERATION::SCALE)
				{
					XMMATRIX _trs = FloatArrayToXMMatrix(trs);
					XMVECTOR scale;
					XMVECTOR rotation;
					XMVECTOR position;
					XMMatrixDecompose(&scale, &rotation, &position, _trs);

					XMFLOAT3 _scale;
					XMStoreFloat3(&_scale, scale);

					model->transform->SetScale(_scale);
				}
			}
		}


		ImGui::Text("W, A, S, D to Move");
		ImGui::Text("Q, E, R, F to Rotate");
		ImGui::Text("Z, X to Move Vertically");
		ImGui::Text("Middle Mouse Drag to Rotate");

		ImGui::Dummy({ 0, 10 });

		ImGui::Checkbox("Music Play", &pause_music);
		ImGui::SliderFloat("Music Volume", &music_volume, 0.0f, 2.0f);

		ImGui::Dummy({ 0, 10 });

		ImGui::SetWindowPos(ImVec2{ 0.0f, 0.0f });
		Vector3 camPos = Camera::GetMainCamera()->GetTransform()->GetPosition();
		Vector3 camRot = Camera::GetMainCamera()->GetTransform()->GetRotation().ToEulerRadian();
		ImGui::Text("cam position: %f, %f, %f", camPos.x, camPos.y, camPos.z);
		ImGui::Text("cam rotation: %f, %f, %f", camRot.x, camRot.y, camRot.z);

		ImGui::Dummy({ 0, 10 });

		ImGui::SliderFloat3("Light Direction", &light->direction.x, -1.0f, 1.0f);
		ImGui::ColorEdit4("Light Color", &light->diffuseColor.r);
		ImGui::SliderFloat("Light Intensity", &light->diffuseIntensity, 1.0f, 30.0f);


		ImGui::Dummy({ 0, 10 });

		ImGui::SliderFloat("Metallic", &metalness, 0.0f, 1.0f);
		ImGui::SliderFloat("Roughness", &roughness, 0.0f, 1.0f);


		ImGui::Checkbox("Use Base Color Map", &use_base_color_map);
		ImGui::Checkbox("Use Normal Map", &use_normal_map);
		ImGui::Checkbox("Use Metallic Map", &use_metallic_map);
		ImGui::Checkbox("Use Roughness Map", &use_roughness_map);
		ImGui::Checkbox("Use IBL", &use_IBL);

		ImGui::Dummy({ 0, 10 });

		ImGui::SliderFloat("Animation Speed", &animation_speed, 0.0f, 2.0f);
		ImGui::Checkbox("Draw Bounding Box", &draw_bounding_box);

		ImGui::Text("Culled mesh num: %d", GetOwner()->culled_mesh_num);


		auto* srm = DogeEngine::Core::GetInstance().GetRenderingManager().GetShaderResourceManager();
		// for Deferred rendering
	/* <24-12-24> 6개
	0 - worldPos xyz / 1 - baseColor rgb, alpha
	2 - albedo rgb, metallic / 3 - normal xyz, roughness
	4 - envSpecular rgb, brdfLookUp x / 5 - irradiance rgb, brdfLookUp y*/


		ImGui::Dummy({ 0, 20 });
		float size = 175.0f;

		ImGui::Text("ShadowMap0");
		ID3D11ShaderResourceView* srv = srm->_DEBUG_GET_SHADOWMAP(0);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));

		ImGui::Dummy({ 0, 10 });
		ImGui::Text("Culled object num: %d", DogeEngine::Core::GetInstance().GetRenderingManager()._DEBUG_CULLED_OBJECT_NUM);
		
		ImGui::Dummy({ 0, 20 });

		ImGui::Text("Gbuffers");
		ImGui::Text("World pos");
		srv = srm->_DEBUG_GET_GBUFFER(0);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));
		ImGui::Text("baseColor + alpha");
		srv = srm->_DEBUG_GET_GBUFFER(1);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));
		ImGui::Text("albedo + metallic");
		srv = srm->_DEBUG_GET_GBUFFER(2);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));
		ImGui::Text("normal + roughness");
		srv = srm->_DEBUG_GET_GBUFFER(3);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));
		ImGui::Text("envSpecular + brdf x");
		srv = srm->_DEBUG_GET_GBUFFER(4);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));
		ImGui::Text("envSpecular + brdf y");
		srv = srm->_DEBUG_GET_GBUFFER(5);
		ImGui::Image((ImTextureID)srv, ImVec2(size, size));



		ImGui::End();
	}
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

void SamplePBRLightingMaster::UpdateMaterial(Object* obj)
{
	if (MeshRenderer* mRenderer = obj->GetComponent<MeshRenderer>(); mRenderer != nullptr)
	{
		Material* mat = mRenderer->material;
		if (mat != nullptr)
		{
			mat->metallic_multiplier = metalness;
			mat->roughness_multiplier = roughness;

			if (mat->GetBaseColorMap() != nullptr) mat->use_base_color_map = use_base_color_map;
			if (mat->GetNormalMap() != nullptr) mat->use_normal_map = use_normal_map;
			if (mat->GetMetallicMap() != nullptr) mat->use_metallic_map = use_metallic_map;
			if (mat->GetRoughnessMap() != nullptr) mat->use_roughness_map = use_roughness_map;
			if (mat->GetEnvironmentSpecularCubemap() != nullptr) mat->use_environment_specular_cubemap = use_IBL;
			if (mat->GetIrradianceCubemap() != nullptr) mat->use_irradiance_cubemap = use_IBL;
			if (mat->GetBRDFLookupTable() != nullptr) mat->use_brdf_lookup_table = use_IBL;

		}
	}

	for (auto child : obj->transform->GetChilds())
	{
		UpdateMaterial(child->GetOwner());
	}
}

void SamplePBRLightingMaster::UpdateAnimation(Object* obj)
{
	/*if (Animator3D* animator = obj->GetComponent<Animator3D>(); animator != nullptr)
	{
		animator->speedMult = animation_speed;
	}*/

	/*for (auto child : obj->transform->GetChilds())
	{
		UpdateAnimation(child->GetOwner());
	}*/
}

void SamplePBRLightingMaster::EditTransform()
{
	ImGui::Dummy(ImVec2(0, 30));

	static ImGuizmo::OPERATION mCurrentGizmoOperation(ImGuizmo::ROTATE);
	static ImGuizmo::MODE mCurrentGizmoMode(ImGuizmo::WORLD);
	if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_T))
		mCurrentGizmoOperation = ImGuizmo::TRANSLATE;
	if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_R))
		mCurrentGizmoOperation = ImGuizmo::ROTATE;
	if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_S))
		mCurrentGizmoOperation = ImGuizmo::SCALE;
	if (ImGui::RadioButton("Translate", mCurrentGizmoOperation == ImGuizmo::TRANSLATE))
		mCurrentGizmoOperation = ImGuizmo::TRANSLATE;
	ImGui::SameLine();
	if (ImGui::RadioButton("Rotate", mCurrentGizmoOperation == ImGuizmo::ROTATE))
		mCurrentGizmoOperation = ImGuizmo::ROTATE;
	ImGui::SameLine();
	if (ImGui::RadioButton("Scale", mCurrentGizmoOperation == ImGuizmo::SCALE))
		mCurrentGizmoOperation = ImGuizmo::SCALE;


	if (mCurrentGizmoOperation != ImGuizmo::SCALE)
	{
		if (ImGui::RadioButton("Local", mCurrentGizmoMode == ImGuizmo::LOCAL))
			mCurrentGizmoMode = ImGuizmo::LOCAL;
		ImGui::SameLine();
		if (ImGui::RadioButton("World", mCurrentGizmoMode == ImGuizmo::WORLD))
			mCurrentGizmoMode = ImGuizmo::WORLD;
	}

	static bool useSnap(false);
	if (ImGui::IsKeyPressed(ImGuiKey::ImGuiKey_V))
		useSnap = !useSnap;
	ImGui::Checkbox("", &useSnap);
	ImGui::SameLine();

	ImGuiIO& io = ImGui::GetIO();
	ImGuizmo::SetRect(0, 0, io.DisplaySize.x, io.DisplaySize.y);
}
