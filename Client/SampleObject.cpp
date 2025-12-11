#include "SampleObject.h"

void SampleObject::Awake()
{
	transform->Rotate(270, 0, 0);
	transform->Translate(0, 0, 8.0f);
	transform->ScaleMult(0.4f, 0.4f, 0.4f);

	mRenderer = AddComponent<MeshRenderer>();
	//mRenderer->model = ResourceManager::GetFBXModel("envy");
	//mRenderer->material = ResourceManager::GetMaterial("base");
}

void SampleObject::Update()
{
}