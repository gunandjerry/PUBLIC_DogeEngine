#include "Camera.h"
#include "Core.h"
#include "Object.h"
#include "Transform.h"
#include "Math.h"
#include "Time.h"

#include "SceneManager.h"
#include "Scene.h"

#include "WindowManager.h"

DOGE_NAMESPACE_BEGIN

Camera::Camera()
{
	default_up_vector = XMVectorSet(0, 1, 0, 0);
	SetSize(Core::GetInstance().GetWindowManager().GetMainWindowClientSize());
}
void Camera::SetSize(SizeF size)
{
	view_size = size;
	aspect_ratio = size.width / size.height;
}
Transform* Camera::GetTransform()
{
	return GetOwner()->transform;
}

Camera* Camera::GetMainCamera()
{
	return Core::GetInstance().GetSceneManager().GetCurrentScene()->mainCamera;
}

Matrix Camera::GetProjectionMatrix()
{
	if (projection_type == ProjectionType::Perspective)
	{
		float fovAngleRadian = XMConvertToRadians(field_of_view / aspect_ratio);
		return XMMatrixPerspectiveFovLH(fovAngleRadian, aspect_ratio, near_plane, far_plane);
	}
	else if (projection_type == ProjectionType::Orthographic)
	{
		float fovAngleRadian = XMConvertToRadians(field_of_view / aspect_ratio);
		// 이거 외않됀대
		return XMMatrixOrthographicLH(view_size.width, view_size.height, near_plane, far_plane);
	}
}

Matrix Camera::GetViewMatrix()
{
	Transform* transform = GetTransform();

	XMVECTOR position = transform->GetPosition().ToXMVECTOR();
	XMVECTOR direction = transform->Forward().ToXMVECTOR();

	if (enable_z_rotation == true)
	{
		XMVECTOR local_up_direction = transform->Up().ToXMVECTOR();
		return XMMatrixLookToLH(position, direction, local_up_direction);
	}
	else if (enable_z_rotation == false)
	{
		return XMMatrixLookToLH(position, direction, default_up_vector);
	}

	// 카메라의 회전은 월드의 업 벡터(통상 0, 1, 0)를 기준으로 이루어지기 때문에, 카메라의 X축 각도가 90 ~ 270도일 때, 즉 업 벡터의 각도를 넘어섰을 때
	// 카메라의 업벡터가 반전되는 문제가 있다. 따라서 90~270도 사이일 땐 업 벡터를 수동으로 반전시키거나 아니면 Clamp로 넘어서지 못 하게 막을 것.
	//XMVECTOR up_direction;
	//float rotX = fmod(transform->GetRotation().x, 360.0f);
	//if (rotX < 0.0f) rotX += 360.0f;
	//if (rotX >= 90.0f && rotX < 270.0f)
	//{
	//	up_direction = XMVectorSet(0, -1, 0, 0);
	//}
	//else
	//{
	//	up_direction = XMVectorSet(0, 1, 0, 0);
	//	//up_direction = XMLoadFloat3(&this->up_direction);
	//}
	//

	//return XMMatrixTranspose(XMMatrixLookToLH(position, direction, up_direction)); // DirectX 행우선 <-> HLSL 열우선
}


//void Camera::EasyMove_ShakeScale(float magnitude, float duration, int frequency, bool startToUpscale, bool shrinkMagnitude, bool restore_transform_when_done)
//{
//	Object* obj = GetOwner();
//
//	float initScale;
//	if (restore_transform_when_done == true) initScale = this->scale;
//
//
//	const float init_magnitude = magnitude;
//	float radian = 0;
//
//	if (frequency <= 0)
//	{
//		frequency = duration / 0.05f;
//	}
//
//	const float radPerSecond = Math::PI * frequency;
//	const float maxRad = radPerSecond * duration;
//
//	float dir;
//	if (startToUpscale) dir = 1.f;
//	else dir = -1.f;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			if (lastUpdate == true && restore_transform_when_done == true)
//			{
//				this->scale = initScale;
//			}
//			else
//			{
//				if (shrinkMagnitude == true)
//				{
//					magnitude = init_magnitude * (maxRad - radian) / maxRad;
//				}
//
//				float dt = Time::GetDeltaTime();
//				this->scale += std::cos(radian) * magnitude * dt * dir;
//				radian += radPerSecond * dt;
//			}
//		}, true, duration, 1);
//}



//Vector2 Camera::ScreenToWorldPoint(Vector2 point)
//{
//	return ScreenToWorldPoint(point.x, point.y);
//}
//Vector2 Camera::ScreenToWorldPoint(float x, float y)
//{
//	Camera* mc = GetMainCamera();
//	Vector3 camPos = mc->GetOwner()->transform->GetPosition();
//
//	Vector2 worldPoint;
//	worldPoint.x = (x * mc->scale) + (camPos.x - mc->width / 2 * mc->scale);
//	worldPoint.y = ((mc->height - y) * mc->scale) + (camPos.y - mc->height / 2 * mc->scale); // y축 반전
//
//	// 카메라 회전 ~ 회전행렬의 역행렬
//	float rad = Math::Deg2Rad(mc->rotation);
//	float oriX = worldPoint.x;
//	float oriY = worldPoint.y;
//	worldPoint.x = oriX * std::cos(rad) + oriY * std::sin(rad);
//	worldPoint.y = -oriX * std::sin(rad) + oriY * std::cos(rad);
//
//
//	return worldPoint;
//}
//Vector2 Camera::WorldToScreenPoint(Vector2 point)
//{
//	return WorldToScreenPoint(point.x, point.y);
//}
//Vector2 Camera::WorldToScreenPoint(float x, float y)
//{
//	Camera* mc = GetMainCamera();
//	Vector3 camPos = mc->GetOwner()->transform->GetPosition();
//
//	Vector2 screenPoint;
//	screenPoint.x = (x - (camPos.x - mc->width * mc->scale / 2)) / mc->scale;
//	screenPoint.y = -((y - mc->height) - (camPos.y - mc->height * mc->scale / 2)) / mc->scale; // y축 반전
//
//	// 카메라 회전 ~ 반대는 회전행렬
//	float rad = Math::Deg2Rad(mc->rotation);
//	float oriX = screenPoint.x;
//	float oriY = screenPoint.y;
//	screenPoint.x = oriX * std::cos(rad) - oriY * std::sin(rad);
//	screenPoint.y = oriX * std::sin(rad) + oriY * std::cos(rad);
//
//	return screenPoint;
//}
//Vector2 Camera::GetScreenPointByRatio(float x, float y)
//{
//	Camera* mainCam = GetMainCamera();
//	if (mainCam == nullptr) return Vector2{ 0,0 };
//	return Vector2{ mainCam->width * x - mainCam->width / 2, mainCam->height * y - mainCam->height / 2 };
//}

DOGE_NAMESPACE_END