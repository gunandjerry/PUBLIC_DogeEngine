#pragma once
#include "DogeDefines.h"
#include "Component.h"
#include "Vector2.h"
#include "Vector3.h"
#include "Size.h"
#include "Matrix.h"
#include "DirectXFramework.h"

// Memo
// 1. 행렬을 다루는 제1원칙은 전치가 필요하다면 전달할 때 전치해서 넘기는 것.

DOGE_NAMESPACE_BEGIN

enum class ProjectionType { Perspective, Orthographic };

class Camera : public Component
{
private:
	SizeF view_size; // 직교 투영에 직접 사용
	float aspect_ratio; // width per height, 원근 투영에 사용
	float field_of_view{ 70.0f }; // 절두체 각도, 원근 투영에 사용

	float near_plane{ 0.1f };
	float far_plane{ 10000.0f };

	XMVECTOR default_up_vector;

	bool enable_z_rotation{ false };

	ProjectionType projection_type{ ProjectionType::Perspective };


public:
	Camera();
	void SetSize(SizeF size);

	class Transform* GetTransform();
	static Camera* GetMainCamera();

	Matrix GetProjectionMatrix();
	Matrix GetViewMatrix();




	// 공사중...
	// 
	// 여기다 따로 두는 건 좀 이상한데, 그냥 카메라 컴포넌트의 scale값을 없애고 BeglongedObject의 스케일값을 이용하는 게 나을 수도 있음
	//void EasyMove_ShakeScale(float magnitude, float duration, int frequency = 0, bool startToUpscale = true, bool shrinkMagnitude = true, bool restore_transform_when_done = false);


	// <08-06> View(클라이언트), Screen(중앙이 0, 0이고 좌우로 클라이언트 크기만큼), World 제각각임 // Screen 좌표는 그냥 좌상단 (0, 0) 클라이언트 좌표 쓰던지 좌표게 이름 명확하게 구분해서 변환하는 함수 각각 만들던지 하자
	//static Vector2 ScreenToWorldPoint(Vector2 point);
	//static Vector2 ScreenToWorldPoint(float x, float y);

	//static Vector2 WorldToScreenPoint(Vector2 point);
	//static Vector2 WorldToScreenPoint(float x, float y);

	// 화면의 좌측 하단을 (0%, 0%)로 삼는다 / UI 오브젝트의 위치를 지정할 때 사용. UI 오브젝트는 스크린의 중점이 (0, 0)인 개조된 스크린 좌표계를 사용한다. 예컨대 비율로 0.2f는 중점을 기준으로 음수 좌표가 된다.
	//static Vector2 GetScreenPointByRatio(float x, float y);
};

DOGE_NAMESPACE_END

using Camera = DogeEngine::Camera;