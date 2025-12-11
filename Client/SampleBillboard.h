//#pragma once
//#include "DogeEngine.h"
//
//class SampleBillboard : public Object
//{
//	Billboard* billboard;
//public:
//	void Awake()
//	{
//		Texture2D* tex = ResourceManager::AddTexture("sample_billboard_texture", L"../Assets/sample.png");
//
//		billboard = new Billboard;
//		billboard->mesh = ResourceManager::GetDefaultBillboardMesh();
//		billboard->texture = tex;
//	}
//	void Update()
//	{
//		// 회전 테스트
//		if (Input::IsPress(KeyCode::O))
//		{
//			billboard->rotation.x += 90 * Time::GetDeltaTime();
//		}if (Input::IsPress(KeyCode::P))
//		{
//			billboard->rotation.y += 90 * Time::GetDeltaTime();
//		}if (Input::IsPress(KeyCode::I))
//		{
//			billboard->rotation.z += 90 * Time::GetDeltaTime();
//		}
//	}
//	void Draw()
//	{
//		DG::Core::GetInstance().GetMainRenderer()->RenderBillboard(billboard);
//	}
//};
