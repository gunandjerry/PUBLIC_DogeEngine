#pragma once
#include "DogeEngine.h"

class ShopKeeper : public Object
{
	Texture* smoke_texture{ nullptr };
	DogeEngine::BillboardMesh* smoke_mesh;
	float elapsed_time{ 0.0f };


	std::vector<Billboard*> smokes;
public:
	void Awake() override;
	void Update() override;
	void Draw() override;
};

