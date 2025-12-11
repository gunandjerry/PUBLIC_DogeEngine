#pragma once
#include "DogeEngine.h"

class SmokeBillboard : public Object
{
public:
	Texture* smoke_texture{ nullptr };
	DogeEngine::BillboardMesh* smoke_mesh;
	Billboard* billboard{ nullptr };
	float scale = 1.0f;
public:
	void Start() override {
		billboard = new Billboard;
		billboard->mesh = smoke_mesh;
		billboard->texture = smoke_texture;

		billboard->position = Vector3{ Random::Range(-0.5f, 0.5f), Random::Range(-0.5f, 0.5f), Random::Range(-0.5f, 0.5f) };
		scale = Random::Range(0.6f, 1.0f);
		billboard->scale = Vector3(scale);
	}
	void Update() override {
		billboard->position.y += 0.8f * Time::GetDeltaTime();
		scale -= 0.2f * Time::GetDeltaTime();
		if (scale < 0.0f) {
			Kill();
			return;
		}
		billboard->scale = Vector3(scale);
	}
	void Draw() override {
		DogeEngine::Core::GetInstance().GetRenderingManager().RenderBillboard(billboard);
	}
};

