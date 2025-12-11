#include "ShopKeeper.h"
#include "SmokeBillboard.h"

void ShopKeeper::Awake()
{
	Material* mat = Resource::AddMaterial("ShopKeeper");

	/*auto* mRenderer = AddComponent<MeshRenderer>();
	mRenderer->mesh = Resource::GetMesh("box$_mesh_key0");
	mRenderer->material = mat;*/

	smoke_texture = Resource::AddTexture("smoke", DIR_ASSET_W("Smoke.png"));
	smoke_mesh = Resource::GetBillboardMesh();
}

void ShopKeeper::Update()
{
	float dt = Time::GetDeltaTime();

	elapsed_time += dt;
	if (elapsed_time >= 0.06f) {
		elapsed_time -= 0.06f;

		SmokeBillboard* smoke = AddObject<SmokeBillboard>();
		smoke->smoke_mesh = smoke_mesh;
		smoke->smoke_texture = smoke_texture;
	}
}

void ShopKeeper::Draw()
{
}
