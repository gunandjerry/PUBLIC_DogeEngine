#pragma once
#include <filesystem>
#include <vector>
#include <string>

#include "DogeEngine.h"

class SamplePBRLightingMaster : public Object
{
	Object* model{ nullptr };
	Object* animated{ nullptr };

	Light* light;

	float metalness = 1.0f;
	float roughness = 0.0f;

	bool draw_bounding_box{ true };

	bool use_normal_map{ true };
	bool use_base_color_map{ true };
	bool use_metallic_map{ true };
	bool use_roughness_map{ true };
	bool use_IBL{ true };

	float animation_speed{ 1.0f };

	bool pause_music{ false };
	float music_volume{ 1.0f };
	AudioManager* audio_manager{ nullptr };
	ParticleSystem* particle_system{ nullptr };

	Object* plane{ nullptr };
	Object* ball{ nullptr };
	std::vector<Object*> dummies;

	Object* Box1{ nullptr };

	static ImGuizmo::OPERATION operation;
public:
	void Awake() override;
	void Update() override;
	void LateUpdate() override;
	void Draw() override;


	void UpdateMaterial(Object* obj);
	void UpdateAnimation(Object* obj);


	// imguizumo sample
	void EditTransform();
};