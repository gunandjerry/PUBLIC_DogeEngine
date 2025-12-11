#include "SampleScene.h"
#include "SampleGameManager.h"
#include "SampleObject.h"
#include "SamplePhysXMaster.h"

#include "SampleCameraController.h"
#include "SamplePBRLigthingMaster.h"

#include "SampleBillboard.h"

void SampleScene::Initialize()
{
	Camera* mainCam = AddAndSetMainCameraObject()->GetComponent<Camera>();
	//mainCam->projection_type = ProjectionType::Orthographic;


	// PBR Lighting Test
	SampleCameraController* cam_controller = AddObject<SampleCameraController>("CamController");
	SamplePBRLightingMaster* master = AddObject<SamplePBRLightingMaster>("GameManager");

	//SampleBillboard* billboard = AddObject<SampleBillboard>("SampleBillboard");

	// 3D Modeling Skeletal Animation Test
	//SampleGameManager* gm = AddObject<SampleGameManager>("GameManager");



	//SimplePhysXMaster* pxMaster = AddObject<SimplePhysXMaster>();
	 
}

void SampleScene::LoadResource()
{
}
