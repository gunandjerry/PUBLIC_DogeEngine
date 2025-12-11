//#pragma once
//#include "DogeEngine.h"
//
//class SimplePhysXMaster : public Object
//{
//	px::PxMaterial* px_material;
//	px::PxScene* px_scene;
//
//
//	std::vector<px::PxRigidDynamic*> pxBoxes;
//	std::vector<Object*> dgBoxes;
//
//	px::PxRigidDynamic* body;
//	px::PxRigidDynamic* body2;
//	Object* box_connected{ nullptr };
//	Object* box_connected2{ nullptr };
//public:
//	void AddPxBoxes()
//	{
//		px::PxPhysics* px_physics = DG::PhysicsManager::GetInstance().GetPhysics();
//		px_scene = DG::Core::GetInstance().GetCurrentScene()->GetPxScene();
//
//		px_material = px_physics->createMaterial(0.5f, 0.5f, 0.6f);
//
//		// create plane rigid mesh
//		px::PxRigidStatic* ground_plane = PxCreatePlane(*px_physics, px::PxPlane(0, 1, 0, 1), *px_material);
//
//		// create scene actor
//		px_scene->addActor(*ground_plane);
//
//
//		px::PxShape* shape = px_physics->createShape(px::PxBoxGeometry(0.5f, 0.5f, 0.5f), *px_material);
//		px::PxU32 size = 30;
//		px::PxTransform tm(px::PxVec3(0));
//		for (px::PxU32 i = 0; i < size; ++i)
//		{
//			for (px::PxU32 j = 0; j < size - i; ++j)
//			{
//				px::PxTransform local_tm(px::PxVec3(px::PxReal(j * 2) - px::PxReal(size - i), px::PxReal(i * 2 + 1), 0) * 0.5f);
//				px::PxRigidDynamic* body = px_physics->createRigidDynamic(tm.transform(local_tm));
//				body->attachShape(*shape);
//				px::PxRigidBodyExt::updateMassAndInertia(*body, 10.0f);
//				px_scene->addActor(*body);
//				pxBoxes.push_back(body);
//				// 슬립모드 전환 임계값
//
//				// 기본이 왜 48f인 지는 모르겠는데, 48은 공중에 떨어지다 멈추는 수준이고, 1.0f 정도가 딱 적당한 듯.
//				body->setSleepThreshold(1.0f);
//			}
//		}
//		shape->release();
//	}
//	void AddDGBoxes()
//	{
//		for (int i = 0; i < pxBoxes.size(); ++i)
//		{
//			Object* box = AddObject<Object>();
//			box->transform->SetScale(0.5f, 0.5f, 0.5f);
//			MeshRenderer* mRenderer = box->AddComponent<MeshRenderer>();
//			mRenderer->mesh = ResourceManager::GetMesh("sample_box_mesh0");
//			mRenderer->material = ResourceManager::GetMaterial("sample_box_material0");
//
//			box->transform->SetPosition(pxBoxes[i]->getGlobalPose().p.x, pxBoxes[i]->getGlobalPose().p.y, -pxBoxes[i]->getGlobalPose().p.z);
//			box->transform->SetRotation(pxBoxes[i]->getGlobalPose().q.x, pxBoxes[i]->getGlobalPose().q.y, pxBoxes[i]->getGlobalPose().q.z, pxBoxes[i]->getGlobalPose().q.w);
//			dgBoxes.push_back(box);
//		}
//
//	}
//	void UpdateTransform()
//	{
//		for (int i = 0; i < pxBoxes.size(); ++i)
//		{
//			Object* box = dgBoxes[i];
//
//			const px::PxTransform& globalPose = pxBoxes[i]->getGlobalPose();
//			const px::PxVec3& position = globalPose.p;
//			box->transform->SetPosition(position.x, position.y, -position.z);
//
//			// PhysX 오른손 + 열우선 -> DirectX 왼손 + 행우선 ~ 개 시 발
//			// 쿼터니언도 대충 어떻게 거시기해서 변환해야 함
//			Quaternion q;
//			q.x = globalPose.q.x;
//			q.y = globalPose.q.y;
//			q.z = globalPose.q.z;
//			q.w = globalPose.q.w;
//
//			box->transform->SetRotation(q);
//		}
//	}
//
//
//
//
//
//
//	void AddStaticBox()
//	{
//		px::PxPhysics* px_physics = DG::PhysicsManager::GetInstance().GetPhysics();
//		px_scene = GetOwner()->GetPxScene();
//		px_material = px_physics->createMaterial(0.5f, 0.5f, 0.5f);
//		px_material->
//
//		px::PxShape* box_shape = px_physics->createShape(px::PxBoxGeometry(1.f, 1.f, 1.f), *px_material);
//
//		// box1
//		px::PxTransform tm(px::PxVec3(0));
//		body = px_physics->createRigidDynamic(tm);
//		body->attachShape(*box_shape);
//		px_scene->addActor(*body);
//		body->setActorFlag(px::PxActorFlag::eDISABLE_GRAVITY, true);
//		body->setRigidBodyFlag(px::PxRigidBodyFlag::eKINEMATIC, false);
//		box_connected = AddObject<Object>();
//		MeshRenderer* mRenderer = box_connected->AddComponent<MeshRenderer>();
//		mRenderer->mesh = ResourceManager::GetMesh("sample_box_mesh0");
//		mRenderer->material = ResourceManager::GetMaterial("sample_box_material0");
//
//		// box2
//		px::PxTransform tm2(px::PxVec3(5, 0, -2));
//		body2 = px_physics->createRigidDynamic(tm2);
//		body2->attachShape(*box_shape);
//		px_scene->addActor(*body2);
//		body2->setActorFlag(px::PxActorFlag::eDISABLE_GRAVITY, true);
//		body2->setRigidBodyFlag(px::PxRigidBodyFlag::eKINEMATIC, false);
//
//		box_connected2 = AddObject<Object>();
//		mRenderer = box_connected2->AddComponent<MeshRenderer>();
//		mRenderer->mesh = ResourceManager::GetMesh("sample_box_mesh0");
//		mRenderer->material = ResourceManager::GetMaterial("sample_box_material0");
//
//		box_shape->release();
//
//
//
//
//		// test
//		box_connected2->transform->SetParent(box_connected->transform);
//	}
//
//	void Awake() override
//	{
//		Object* obj = ResourceManager::LoadFBXModel("sample_box", L"../Assets/doge_box.fbx", true);
//		obj->Kill();
//
//
//		Light* light = AddComponent<Light>();
//		light->direction = Vector3(0.1f, -0.5f, 0.9f);
//
//		//AddPxBoxes();
//		//AddDGBoxes();
//		AddStaticBox();
//	}
//	void Update() override
//	{
//		px_scene->simulate(1.0f / 60.0f);
//		px_scene->fetchResults(true);
//
//
//		/*if (Input::IsDown(KeyCode::Space))
//		{
//			Vector3 camPos = Camera::GetMainCamera()->GetTransform()->GetPosition();
//			Vector3 camDir = Camera::GetMainCamera()->GetTransform()->Forward();
//			float power = 100.0f;
//
//			px::PxTransform t(px::PxVec3(camPos.x, camPos.y, -camPos.z));
//			px::PxSphereGeometry geometry(3);
//			px::PxVec3 velocity(camDir.x * power, camDir.y * power, -camDir.z * power);
//
//
//			px::PxPhysics* px_physics = DG::PxManager::GetInstance().GetPhysics();
//			px::PxRigidDynamic* dynamic = PxCreateDynamic(*px_physics, t, geometry, *px_material, 10.0f);
//			dynamic->setAngularDamping(0.5f);
//			dynamic->setLinearVelocity(velocity);
//			px_scene->addActor(*dynamic);
//		}*/
//
//
//
//		if (Input::IsPress(KeyCode::L))
//		{
//			body->addTorque(px::PxVec3(0, -1, 0));
//		}
//		if (Input::IsPress(KeyCode::J))
//		{
//			body->addTorque(px::PxVec3(0, 1, 0));
//		}
//		if (Input::IsPress(KeyCode::I))
//		{
//			body->addTorque(px::PxVec3(1, 0, 0));
//		}
//		if (Input::IsPress(KeyCode::K))
//		{
//			body->addTorque(px::PxVec3(-1, 0, 0));
//		}
//
//		UpdateBoxTransform(box_connected, body);
//		UpdateBoxTransform(box_connected2, body2);
//		//UpdateTransform();
//	}
//
//
//
//	void UpdateBoxTransform(Object* connected, px::PxRigidDynamic* dynamic)
//	{
//		const px::PxTransform& globalPose = dynamic->getGlobalPose();
//		const px::PxVec3& pos = globalPose.p;
//		// PhysX는 오른손 좌표계
//		connected->transform->SetPosition(pos.x, pos.y, -pos.z);
//
//		const px::PxQuat& quat = globalPose.q;
//
//		float angle{ 0.0f };
//		px::PxVec3 axis;
//		quat.toRadiansAndUnitAxis(angle, axis);
//		Quaternion _quat;
//		_quat.x = -quat.x;
//		_quat.y = -quat.y;
//		_quat.z = quat.z;
//		_quat.w = quat.w;
//		connected->transform->SetRotation(_quat);
//	}
//};
//
//
//
//
//
