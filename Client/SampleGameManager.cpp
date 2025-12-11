//#include "SampleGameManager.h"
//
//
//void SampleGameManager::Awake()
//{
//	// --------------------------------------------------------------------------
//
//	// 예시1. Sole Mesh Model FBX 파일로 로드
//	/*Object* model = Resource::LoadFBXModel("model", L"../Bin/Resources/Apple/apple.fbx", true);
//	MeshRenderer* mRenderer = model->GetComponent<MeshRenderer>();*/
//
//	// 좀 더 복잡한 메쉬
//	//Object* model = Resource::LoadFBXModel("model", L"../Bin/Resources/Character/Character.fbx", true);
//
//	// --------------------------------------------------------------------------
//
//	// 예시2. Sole Mesh Model 수동 로드
//	/*Object* model = AddObject<Object>();
//	MeshRenderer* mRenderer = model->AddComponent<MeshRenderer>();
//	auto meshes = Resource::AddMeshFromFBXFile("model", L"../Bin/Resources/Apple/apple.fbx");
//	mRenderer->mesh = meshes[0];
//	Texture* tex1 = Resource::AddTexture("sample_diffuse", L"../Bin/Resources/Apple/tgzoahbpa_4K_Albedo.jpg");
//	Texture* tex2 = Resource::AddTexture("sample_normal", L"../Bin/Resources/Apple/tgzoahbpa_4K_Normal_LOD0.jpg");
//	Material * material = Resource::AddMaterial("sample_material");
//	material->diffuseMap = tex1;
//	material->normalMap = tex2;
//	mRenderer->material = material;*/
//
//	// --------------------------------------------------------------------------
//
//	// 예시3. Multiple Mesh Model FBX 파일로 로드
//	/*model = Resource::LoadFBXModel("model", L"../Bin/Resources/Tsubaki/armatueur_yx_change.fbx", true);
//	model->transform->Rotate(-90, 0, 0);*/
//
//	// --------------------------------------------------------------------------
//
//	// 예시4. Multiple Mesh Model 수동 로드
//	//std::vector<Mesh*> meshes = Resource::AddMeshFromFBXFile("model", L"../Bin/Resources/Tsubaki/Avatar_Female_Size01_Tsubaki_Model (Fixed).fbx");
//	//Object* uppermost = AddObject<Object>();
//	//uppermost->transform->Rotate(-90, 0, 0);
//
//	//Object* body = AddObject<Object>();
//	//body->transform->SetParent(uppermost->transform);
//	//MeshRenderer* renderer = body->AddComponent<MeshRenderer>();
//	//renderer->mesh = meshes[0];
//	//renderer->material = Resource::AddMaterial("body");
//	//Texture* body_diffuse = Resource::AddTexture("body_diffuse", L"../Bin/Resources/Tsubaki/Tsubaki_Body_D.png");
//	//Texture* body_normal = Resource::AddTexture("body_normal", L"../Bin/Resources/Tsubaki/Tsubaki_Body_N.png");
//	//renderer->material->diffuseMap = body_diffuse;
//	//renderer->material->normalMap = body_normal;
//
//	//Object* head = AddObject<Object>();
//	//head->transform->SetParent(uppermost->transform);
//	//renderer = head->AddComponent<MeshRenderer>();
//	//renderer->mesh = meshes[1];
//	//renderer->material = Resource::AddMaterial("head");
//	//Texture* head_diffuse = Resource::AddTexture("head_diffuse", L"../Bin/Resources/Tsubaki/Tsubaki_Face_D.png");
//	//renderer->material->diffuseMap = head_diffuse;
//
//	//Object* leg = AddObject<Object>();
//	//leg->transform->Rotate(90, 0, 0); // ?????????????????????????
//	//leg->transform->SetParent(uppermost->transform);
//	//renderer = leg->AddComponent<MeshRenderer>();
//	//renderer->mesh = meshes[2];
//	//renderer->material = Resource::AddMaterial("leg");
//	//Texture* leg_diffuse = Resource::AddTexture("leg_diffuse", L"../Bin/Resources/Tsubaki/Tsubaki_Body_D.png");
//	//Texture* leg_normal = Resource::AddTexture("leg_normal", L"../Bin/Resources/Tsubaki/Tsubaki_Body_N.png");
//	//renderer->material->diffuseMap = leg_diffuse;
//	//renderer->material->normalMap = leg_normal;
//
//	//Object* hair = AddObject<Object>();
//	//hair->transform->SetParent(uppermost->transform);
//	//renderer = hair->AddComponent<MeshRenderer>();
//	//renderer->mesh = meshes[3];
//	//renderer->material = Resource::AddMaterial("hair");
//	//Texture* hair_diffuse = Resource::AddTexture("hair_diffuse", L"../Bin/Resources/Tsubaki/Tsubaki_Hair_D.png");
//	//Texture* hair_normal = Resource::AddTexture("hair_normal", L"../Bin/Resources/Tsubaki/Tsubaki_Hair_N.png");
//	//renderer->material->diffuseMap = hair_diffuse;
//	//renderer->material->normalMap = hair_normal;
//
//	// --------------------------------------------------------------------------
//	
//
//
//
//
//
//	// ------------------- TEST ----------------------
//
//	// 1. Sole Mesh Model & Animation
//
//	/*Object* model = Resource::LoadFBXModel("model", L"../Bin/Resources/RoboSample/Capoeira.fbx", true);
//	model->transform->Translate(0, 0, 25);
//	model->transform->ScaleMult(0.1f, 0.1f, 0.1f);
//
//	Animation3D* sample_anim = Resource::GetAnimation("model_animation0");
//	auto animator = model->AddComponent<Animator3D>();
//	animator->SetAnimation(sample_anim);
//	imgui_inspect_target1 = model;*/
//
//
//	// 2. Multi Mesh Model & Animation
//
//	//Object* model = Resource::LoadFBXModel("model", L"../Bin/Resources/Runner/model.fbx", true);
//	//model->transform->Translate(0, 0, 25);
//	//model->transform->ScaleMult(10.1f, 10.1f, 10.1f);
//	//model->transform->Rotate(-90, 0, 0);
//
//	//Animation3D* sample_anim = Resource::GetAnimation("model_animation0");
//	//auto childs = model->transform->GetChilds();
//	//for (int i = 0; i < childs.size(); ++i)
//	//{
//	//	auto animator = childs[i]->GetOwner()->AddComponent<Animator3D>();
//	//	animator->SetAnimation(sample_anim);
//	//	//childs[i]->GetOwner()->GetComponent<MeshRenderer>()->mesh->boneMap.clear();
//	//	//childs[i]->GetOwner()->GetComponent<MeshRenderer>()->mesh->boneVector.clear();
//	//}
//	//imgui_inspect_target1 = childs[0]->GetOwner();
//	//imgui_inspect_target2 = childs[1]->GetOwner();
//
//	// ------------------- TEST ----------------------
//
//	//Object* model = Resource::LoadFBXModel("model", L"../Bin/Resources/SwordMan/Sword and Shield Pack/Paladin J Nordstrom.fbx", true);
//	//model->transform->Translate(0, 0, 25);
//	//model->transform->ScaleMult(0.1f, 0.1f, 0.1f);
//	//model->transform->Rotate(0, 0, 0);
//
//	//Animation3D* sample_anim = Resource::GetAnimation("model_animation0");
//	//auto childs = model->transform->GetChilds();
//	//for (int i = 0; i < childs.size(); ++i)
//	//{
//	//	auto animator = childs[i]->GetOwner()->AddComponent<Animator3D>();
//	//	animator->SetAnimation(sample_anim);
//	//	//childs[i]->GetOwner()->GetComponent<MeshRenderer>()->mesh->boneMap.clear();
//	//	//childs[i]->GetOwner()->GetComponent<MeshRenderer>()->mesh->boneVector.clear();
//	//}
//	//imgui_inspect_target1 = childs[0]->GetOwner();
//	//imgui_inspect_target2 = childs[1]->GetOwner();
//
//
//
//
//
//
//	model = Resource::LoadFBXModel("model", L"../Assets/Paladin/Paladin WProp J Nordstrom with sword and shield.fbx", true);
//	//Texture* toonRampSample = Resource::AddTexture("toon_ramp_sample", L"../Resources/Paladin/toon_ramp_sample.png");
//
//	model->transform->SetScale(0.1f, 0.1f, 0.1f);
//
//
//	auto pathes = GetFileNamesInCertainDir(L"../Assets/Paladin/Animations/");
//	int animIdx = 0;
//	for (auto a : pathes)
//	{
//		auto _anims = Resource::AddAnimationsFromFBX("anim" + std::to_string(animIdx) + "_", L"../Assets/Paladin/Animations/" + a);
//		animIdx++;
//
//		std::copy(_anims.begin(), _anims.end(), std::back_inserter(animations));
//	}
//
//	auto childs = model->transform->GetChilds();
//	for (int i = 0; i < childs.size(); ++i)
//	{
//		auto animator = childs[i]->GetOwner()->AddComponent<Animator3D>();
//		animator->SetAnimation(animations[0]);
//
//		// toon ramp test
//		//childs[i]->GetOwner()->GetComponent<MeshRenderer>()->material->diffuseMap = toonRampSample;
//	}
//
//
//
//
//	cam = Camera::GetMainCamera();
//	Light* light = AddComponent<Light>();
//
//	SetObjectLayer(ObjectLayer::UI);
//
//
//	Object* dummy = AddObject<Object>(Vector3{ 20, 0, 0 });
//	dummy->transform->SetScale(0.12f, 0.12f, 0.12f);
//	MeshRenderer* mr = dummy->AddComponent<MeshRenderer>();
//	mr->mesh = Resource::GetMesh("model_mesh1");
//	mr->material = Resource::GetMaterial("model_material0");
//	Animator3D* an = dummy->AddComponent<Animator3D>();
//	an->SetAnimation(Resource::GetAnimation("anim30_0"));
//	an->isLoop = true;
//	an->Play();
//}
//
//void SampleGameManager::Update()
//{
//	float dt = Time::GetDeltaTime();
//
//
//
//	if (Input::IsDown(KeyCode::MouseMiddle) || Input::IsPress(KeyCode::MouseMiddle))
//	{
//		if (onDrag == false)
//		{
//			onDrag = true;
//			prevMousePos = Input::GetMousePos();
//		}
//		else
//		{
//			Vector2 curMousePos = Input::GetMousePos();
//			Vector2 diff = curMousePos - prevMousePos;
//
//			OnDragMouse(diff);
//
//			prevMousePos = curMousePos;
//		}
//	}
//	else
//	{
//		onDrag = false;
//	}
//
//
//
//
//	if (Input::IsPress(KeyCode::W))
//	{
//		Vector3 movement = cam->GetTransform()->Forward() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//	else if (Input::IsPress(KeyCode::S))
//	{
//		Vector3 movement = cam->GetTransform()->Back() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//
//	if (Input::IsPress(KeyCode::A))
//	{
//		Vector3 movement = cam->GetTransform()->Left() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//	else if (Input::IsPress(KeyCode::D))
//	{
//		Vector3 movement = cam->GetTransform()->Right() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//	if (Input::IsPress(KeyCode::Z))
//	{
//		Vector3 movement = cam->GetTransform()->Up() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//	else if (Input::IsPress(KeyCode::X))
//	{
//		Vector3 movement = cam->GetTransform()->Down() * move_speed * dt;
//		cam->GetTransform()->Translate(movement);
//	}
//
//	if (Input::IsPress(KeyCode::Q))
//	{
//		cam->GetTransform()->Rotate(0, -rotate_speed * dt, 0);
//	}
//	else if (Input::IsPress(KeyCode::E))
//	{
//		cam->GetTransform()->Rotate(0, rotate_speed * dt, 0);
//	}
//
//	if (Input::IsPress(KeyCode::R))
//	{
//		cam->GetTransform()->Rotate(-rotate_speed * dt, 0, 0);
//	}
//	else if (Input::IsPress(KeyCode::F))
//	{
//		cam->GetTransform()->Rotate(rotate_speed * dt, 0, 0);
//	}
//
//
//
//
//
//	auto _childs = model->transform->GetChilds();
//	std::vector<Animator3D*> animators;
//	for (auto t : _childs)
//	{
//		animators.push_back(t->GetOwner()->GetComponent<Animator3D>());
//	}
//	bool isDone = false;
//	for (auto a : animators)
//	{
//		if (a == nullptr) continue;
//		if (a->IsAnimationDone() == true)
//		{
//			isDone = true;
//			break;
//		}
//	}
//	if (isDone == true) NextAnimation();
//}
//
//void SampleGameManager::Draw()
//{
//	// ImGui Sample
//	ImGui_ImplDX11_NewFrame();
//	ImGui_ImplWin32_NewFrame();
//	ImGui::NewFrame();
//	{
//		//ImGui::ShowDemoWindow();
//		ImGui::Begin("Hello, world!");
//		ImGui::SetWindowPos(ImVec2{ 0.0f, 0.0f });
//		Vector3 camPos = Camera::GetMainCamera()->GetTransform()->GetPosition();
//		Vector3 camRot = Camera::GetMainCamera()->GetTransform()->GetRotation().ToEulerRadian();
//		ImGui::Text("cam position: %f, %f, %f", camPos.x, camPos.y, camPos.z);
//		ImGui::Text("cam rotation: %f, %f, %f", camRot.x, camRot.y, camRot.z);
//		ImGui::Dummy({ 0, 10 });
//
//
//		// Lights
//		ImGui::Dummy({ 0, 30 });
//		ImGui::ColorEdit4("Ambient Light Color", &GetOwner()->ambientLight_color.r);
//		ImGui::SliderFloat("Ambient Light Intensity", &GetOwner()->ambientLight_intensity, 0.0f, 2.0f);
//
//		Light* light = GetComponent<Light>();
//		if (light != nullptr)
//		{
//			ImGui::ColorEdit4("Directional Light Color", &light->diffuseColor.r);
//			ImGui::SliderFloat3("Directional Light Direction", &light->direction.x, -1.0f, 1.0f);
//			ImGui::SliderFloat("Directional Light Intensity", &light->diffuseIntensity, 0.0f, 2.0f);
//			ImGui::ColorEdit4("Specular Light Color", &light->specularColor.r);
//			ImGui::SliderFloat("Specular Light Intensity", &light->specularIntensity, 0.0f, 2.0f);
//			ImGui::SliderFloat("Specular Highlight Attenuation", &GetOwner()->specularLight_attenuation, 0.0f, 100.0f, "%.3f");
//		}
//
//
//		if (model != nullptr)
//		{
//			auto _childs = model->transform->GetChilds();
//			std::vector<Animator3D*> animators;
//			for (auto t : _childs)
//			{
//				animators.push_back(t->GetOwner()->GetComponent<Animator3D>());
//			}
//
//			ImGui::Dummy({ 0, 30 });
//			ImGui::Text("Animation Index: %d", animationIndex);
//			if(ImGui::Button("Prev Animation"))
//			{
//				PrevAnimation();
//			}
//			ImGui::SameLine();
//			if (ImGui::Button("Next Animation"))
//			{
//				NextAnimation();
//			}
//
//			if (ImGui::Button("Play"))
//			{
//				for (auto a : animators)
//				{
//					a->Play();
//				}
//			};
//			ImGui::SameLine();
//			if (ImGui::Button("Stop"))
//			{
//				for (auto a : animators)
//				{
//					a->Pause();
//				}
//			}
//			ImGui::SameLine();
//			if (ImGui::Button("Reset"))
//			{
//				for (auto a : animators)
//				{
//					a->Reset();
//				}
//			}
//			ImGui::SliderFloat("Animation Speed Mult", &animationSpeedMult, 0.0f, 2.0f);
//		}
//
//
//		/*if (imgui_inspect_target1 != nullptr)
//		{
//			ImGui::Dummy({ 0, 30 });
//			ImGui::Text("Object");
//
//			Transform* tr = imgui_inspect_target1->transform;
//			ImGui::SliderFloat3("Position", &tr->_DEBUG_GET_POSITION_REFERENCE()->x, -10.0f, 10.0f, "%.2f");
//			ImGui::SliderFloat3("Rotation", &tr->_DEBUG_GET_ROTATION_REFERENCE()->x, 0.0f, 360.0f, "%.0f");
//			ImGui::SliderFloat3("Scale", &tr->_DEBUG_GET_SCALE_REFERENCE()->x, -10.0f, 10.0f, "%.2f");
//
//			ImGui::Dummy({ 0, 10 });
//			Material* material = imgui_inspect_target1->GetComponent<MeshRenderer>()->material;
//			ImGui::ColorEdit4("Base Color", &material->baseColor.r);
//			ImGui::ColorEdit4("Ambient Reflect Color", &material->ambientReflectColor.r);
//			ImGui::SliderFloat("Amibent Reflect Strength", &material->ambientReflectStrength, 0.0f, 2.0f);
//			ImGui::ColorEdit4("Diffuse Reflect Color", &material->diffuseReflectColor.r);
//			ImGui::SliderFloat("Diffuse Reflect Strength", &material->diffuseReflectStrength, 0.0f, 2.0f);
//			ImGui::ColorEdit4("Specular Reflect Color", &material->specularReflectColor.r);
//			ImGui::SliderFloat("Specular Reflect Strength", &material->specularReflectStrength, 0.0f, 2.0f);
//			ImGui::SliderFloat("Shiness", &material->shiness, 0.0f, 100.0f);
//
//			ImGui::Dummy({ 0, 10 });
//			ImGui::Checkbox("Use Diffuse Map", &material->use_diffuse_map);
//			ImGui::Checkbox("Use Normal Map", &material->use_normal_map);
//			ImGui::Checkbox("Use Specular Map", &material->use_specular_map);
//			ImGui::Checkbox("Use Emissive Map", &material->use_emissive_map);
//			ImGui::Checkbox("Use Opacity Map", &material->use_opacity_map);
//		}*/
//		
//		ImGui::End();
//	}
//	ImGui::Render();
//	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
//
//
//	auto childs = model->transform->GetChilds();
//	for (auto c : childs)
//	{
//		auto animator3d = c->GetOwner()->GetComponent<Animator3D>();
//		if (animator3d != nullptr)
//		{
//			animator3d->speedMult = animationSpeedMult;
//		}
//	}
//}
//
//void SampleGameManager::OnDragMouse(Vector2 movement)
//{
//	float pixelPerDegree = 20; // n 픽셀 이동량마다 1도 회전
//
//	if (cam == nullptr) return;
//
//	float pitch = -movement.y / pixelPerDegree;
//	float yaw = movement.x / pixelPerDegree;
//
//	float rotX = fmod(cam->GetTransform()->GetRotation().x, 360.0f);
//	if (rotX < 0.0f) rotX += 360.0f;
//
//	if (rotX >= 90.0f || rotX < 270.0f)
//	{
//		cam->GetTransform()->Rotate(pitch, -yaw, 0);
//	}
//	else
//	{
//		cam->GetTransform()->Rotate(pitch, yaw, 0);
//	}
//
//	// 90~270도 사이 예외처리에 관해선 Camera::GetViewMatrix() 주석 참고
//}
//
//std::vector<std::wstring> SampleGameManager::GetFileNamesInCertainDir(const std::wstring path)
//{
//	namespace fs = std::filesystem;
//
//	std::vector<std::wstring> files;
//
//	for (const auto& entry : fs::directory_iterator(path))
//	{
//		if (entry.is_regular_file())
//		{
//			files.push_back(entry.path().filename().wstring());
//		}
//	}
//
//	return files;
//}
//
//void SampleGameManager::PrevAnimation()
//{
//	auto _childs = model->transform->GetChilds();
//	std::vector<Animator3D*> animators;
//	for (auto t : _childs)
//	{
//		animators.push_back(t->GetOwner()->GetComponent<Animator3D>());
//	}
//
//	if (animationIndex <= 0) animationIndex = 48;
//	else animationIndex--;
//	for (auto a : animators)
//	{
//		a->SetAnimation(animations[animationIndex]);
//	}
//}
//
//void SampleGameManager::NextAnimation()
//{
//	auto _childs = model->transform->GetChilds();
//	std::vector<Animator3D*> animators;
//	for (auto t : _childs)
//	{
//		animators.push_back(t->GetOwner()->GetComponent<Animator3D>());
//	}
//
//	if (animationIndex >= 48) animationIndex = 0;
//	else animationIndex++;
//	for (auto a : animators)
//	{
//		a->SetAnimation(animations[animationIndex]);
//	}
//}
