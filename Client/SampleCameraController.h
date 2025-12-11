#pragma once
#include "DogeEngine.h"

class SampleCameraController : public Object
{
	Camera* cam;
	bool onDrag{ false };
	Vector2 prevMousePos;
	float move_speed = 50.0f;
	float rotate_speed = 60.0f;
public:
	void Awake()
	{
		cam = Camera::GetMainCamera();
	}
	void Update()
	{
		float dt = Time::GetDeltaTime();

		if (Input::IsDown(KeyCode::Esc))
		{
			DogeEngine::Core::GetInstance().ShutDownGame();
			return;
		}





		if (Input::IsDown(KeyCode::MouseMiddle) || Input::IsPress(KeyCode::MouseMiddle))
		{
			if (onDrag == false)
			{
				onDrag = true;
				prevMousePos = Input::GetMousePositionRatio();
			}
			else
			{
				Vector2 curMousePos = Input::GetMousePositionRatio();
				Vector2 diff = curMousePos - prevMousePos;

				OnDragMouse(diff);

				prevMousePos = curMousePos;
			}
		}
		else
		{
			onDrag = false;
		}




		if (Input::IsPress(KeyCode::W))
		{
			Vector3 movement = cam->GetTransform()->Forward() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}
		else if (Input::IsPress(KeyCode::S))
		{
			Vector3 movement = cam->GetTransform()->Back() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}

		if (Input::IsPress(KeyCode::A))
		{
			Vector3 movement = cam->GetTransform()->Left() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}
		else if (Input::IsPress(KeyCode::D))
		{
			Vector3 movement = cam->GetTransform()->Right() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}
		if (Input::IsPress(KeyCode::Z))
		{
			Vector3 movement = cam->GetTransform()->Up() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}
		else if (Input::IsPress(KeyCode::X))
		{
			Vector3 movement = cam->GetTransform()->Down() * move_speed * dt;
			cam->GetTransform()->Translate(movement);
		}

		if (Input::IsPress(KeyCode::Q))
		{
			//cam->GetTransform()->RotateWorldSpace(0, -rotate_speed * dt, 0);
			cam->GetTransform()->RotateWorldSpaceY(-rotate_speed * dt);
		}
		else if (Input::IsPress(KeyCode::E))
		{
			//cam->GetTransform()->RotateWorldSpace(0, rotate_speed * dt, 0);
			cam->GetTransform()->RotateWorldSpaceY(rotate_speed* dt);
		}

		if (Input::IsPress(KeyCode::R))
		{
			//Vector3 euler = cam->GetTransform()->GetRotation().ToEulerRadian();
			//if (Math::Rad2Deg(euler.x - rotate_speed * dt) > -89.5f)
				//cam->GetTransform()->RotateWorldSpace(-rotate_speed * dt, 0, 0);
				cam->GetTransform()->RotateWorldSpaceByLocalX(-rotate_speed * dt);
		}
		else if (Input::IsPress(KeyCode::F))
		{
			//Vector3 euler = cam->GetTransform()->GetRotation().ToEulerRadian();
			//if (Math::Rad2Deg(euler.x + rotate_speed * dt) < 89.5f)
				//cam->GetTransform()->RotateWorldSpace(rotate_speed * dt, 0, 0);
				cam->GetTransform()->RotateWorldSpaceByLocalX(rotate_speed* dt);
		}
	}
	void OnDragMouse(Vector2 movement)
	{
		movement *= 1000;
		float pixelPerDegree = 20; // n 픽셀 이동량마다 1도 회전

		if (cam == nullptr) return;

		float pitch = -movement.y / pixelPerDegree;
		float yaw = movement.x / pixelPerDegree;

		float rotX = fmod(cam->GetTransform()->GetRotation().x, 360.0f);
		if (rotX < 0.0f) rotX += 360.0f;

		if (rotX >= 90.0f || rotX < 270.0f)
		{
			cam->GetTransform()->RotateWorldSpaceByLocalX(pitch);
			cam->GetTransform()->RotateWorldSpaceY(-yaw);
		}
		else
		{
			cam->GetTransform()->RotateWorldSpaceByLocalX(pitch);
			cam->GetTransform()->RotateWorldSpaceY(yaw);
		}

		// 90~270도 사이 예외처리에 관해선 Camera::GetViewMatrix() 주석 참고
	}
};