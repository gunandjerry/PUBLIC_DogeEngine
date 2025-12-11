//#pragma once
//#include <filesystem>
//#include <vector>
//#include <string>
//
//#include "DogeEngine.h"
//
//class SampleGameManager : public Object
//{
//	Camera* cam = nullptr;
//	float move_speed{ 10.0f };
//	float rotate_speed{ 60.0f };
//
//	bool onDrag = false;
//	Vector2 prevMousePos{ 0, 0 };
//
//	Vector3 test_rotation_1{ 90, 60,30 };
//	Vector3 test_rotation_2{ 45, 15, 70 };
//public:
//	Object* model{ nullptr };
//
//	float animationSpeedMult = 1.0f;
//	int animationIndex = 0;
//	std::vector<Animation3D*> animations;
//	
//
//	void Awake() override;
//	void Update() override;
//	void Draw() override;
//
//	void OnDragMouse(Vector2 movement);
//
//	std::vector<std::wstring> GetFileNamesInCertainDir(std::wstring path);
//
//
//	void PrevAnimation();
//	void NextAnimation();
//};