#include "ShopSimulatorScene.h"
#include "ShopKeeper.h"
#include "Customer.h"
#include "SampleCameraController.h"

void ShopSimulatorScene::Initialize()
{
	LoadResource();
	
	Object* main_camera = AddAndSetMainCameraObject();
	main_camera->transform->SetPosition(0, 0, -20);


	AddObject<SampleCameraController>();
	AddObject<ShopKeeper>("Player", Vector3{ 0, 0, 20 });
	//AddObject<Customer>("Customer", Vector3{ 0, 0, 10 });

}

void ShopSimulatorScene::LoadResource()
{
	Object* dummy = Resource::LoadFBXModel("box", DIR_ASSET_W("Box.fbx"));
	
	dummy->Kill();
}
