#include "Transform.h"
#include "Math.h"
#include "Object.h"
#include "Time.h"
#include "Scene.h"
#include "ObjectManager.h"

DOGE_NAMESPACE_BEGIN

Transform::~Transform()
{
	if (parent == nullptr) return; // 루트 트랜스폼과 부모를 따라 죽는 애들은 여기로 빠짐

	// 자식이 부모보다 나중에 생성됐다면 부모가 죽고 자식이 따라 죽을 때 부모의 Transform이 먼저 제거되고 그 뒤에
	// 자식의 Transform이 제거되기 때문에, 자식의 Transform도 초기화를 해줘야 한다.
	
	// 루트 트랜스폼이 아니라면 반드시 부모가 존재함
	parent->childs.erase(this);
	// 내 자식들은 임시적으로 부모가 없는 상태로 만들고 지워지도록 함
	for (auto c : childs)
	{
		c->parent = nullptr;
	}
}
Vector3 Transform::GetPosition() const
{
	if (parent == nullptr)
	{
		return local_position;
	}
	else
	{
		// Matrix는 모든 Update가 끝나고 1회 업데이트 하므로 어쩔 수 없이 Update 내에서 월드 좌표를 구할 땐 재귀적으로 올라갈 수밖에 없다.
		// 렌더링 등 매 프레임 실시해야 하는 작업에는 매 프레임 Scene의 RootTransform으로부터 재귀적으로 내려가며 갱신하는 방식을 사용한다.
		XMVECTOR world_pos = XMVectorAdd(parent->GetPosition(), XMVector3Rotate(XMVectorMultiply(local_position, parent->GetScale()), parent->GetRotation()));
		Vector3 result;
		XMStoreFloat3(&result, world_pos);
		return result;
	}
}
Vector3 Transform::GetLocalPosition() const
{
	return local_position;
}
void Transform::SetPosition(Vector3 vec)
{
	local_position = vec;
}
void Transform::SetPosition(float x, float y, float z)
{
	local_position.x = x;
	local_position.y = y;
	local_position.z = z;
}
void Transform::SetPositionX(float x)
{
	local_position.x = x;
}
void Transform::SetPositionY(float y)
{
	local_position.y = y;
}
void Transform::SetPositionZ(float z)
{
	local_position.z = z;
}
Quaternion Transform::GetRotation() const
{
	if (parent == nullptr)
	{
		return local_rotation;
	}
	else
	{
		return parent->GetRotation() * local_rotation;
	}
}
Quaternion Transform::GetLocalRotation() const
{
	return local_rotation;
}
void Transform::SetRotation(Quaternion quat)
{
	local_rotation = quat;
}
void Transform::SetRotation(float x, float y, float z, float w)
{
	local_rotation.x = x;
	local_rotation.y = y;
	local_rotation.z = z;
	local_rotation.w = w;
}
void Transform::SetRotationEuler(Vector3 euler)
{
	SetRotationEuler(euler.x, euler.y, euler.z);
}
void Transform::SetRotationEuler(float x, float y, float z)
{
	local_rotation = Quaternion::ConvertFromEulerAngle(x, y, z, true);
}

Vector3 Transform::GetScale() const
{
	if (parent == nullptr)
	{
		return local_scale;
	}
	else
	{
		return parent->GetScale() * local_scale;
	}
}
Vector3 Transform::GetLocalScale() const
{
	return local_scale;
}
void Transform::SetScale(Vector3 vec)
{
	local_scale = vec;
}

void Transform::SetScale(float x, float y, float z)
{
	local_scale.x = x;
	local_scale.y = y;
	local_scale.z = z;
}

void Transform::SetScaleX(float x)
{
	local_scale.x = x;
}
void Transform::SetScaleY(float y)
{
	local_scale.y = y;
}
void Transform::SetScaleZ(float z)
{
	local_scale.z = z;
}

//void Transform::LookAt(Transform* other)
//{
//	Vector3 dPos = other->GetPosition() - GetPosition();
//	float degree = Math::Rad2Deg(-atan2f(dPos.y, dPos.x));
//	rotation.z = degree;
//}
//void Transform::LookAt(Vector3 dPos)
//{
//	dPos = dPos - GetPosition();
//	float degree = Math::Rad2Deg(-atan2f(dPos.y, dPos.x));
//	rotation.z = degree;
//}

Transform* Transform::GetParent() const
{
	return parent;
}
void Transform::SetParent(Transform* _parent)
{
	MakeRelationship(_parent, this);
}
std::vector<Transform*> Transform::GetChilds()
{
	std::vector<Transform*> _childs;

	for (auto iter = childs.begin(); iter != childs.end(); ++iter)
	{
		_childs.push_back(*iter);
	}

	return _childs;
}
std::unordered_set<Transform*>* Transform::GetChildsRaw()
{
	return &childs;
}
//void Transform::SetChild(Transform* _child)
//{
//	MakeRelationship(this, _child);
//}

void Transform::MakeRelationship(Transform* _parent, Transform* _child)
{
	if (_child == nullptr)
	{
		return;
	}
	// 부모를 널로 설정 -> 루트 트랜스폼을 부모로 둔다.
	if (_parent == nullptr)
	{
		Transform* root_transform = _child->GetOwner()->GetOwner()->GetRootTransform();

		// 자식이 이미 다른 부모를 가졌던 경우
		if (_child->parent != nullptr) // 부모가 root transform일 때도 처리해줘야 함...
		{
			_child->parent->childs.erase(_child);
		}
		_child->parent = root_transform;
		root_transform->childs.insert(_child);
		return;
	}
	else
	{
		// 자식이 이미 다른 부모를 가졌던 경우
		if (_child->parent != nullptr)
		{
			_child->parent->childs.erase(_child);
		}
		_child->parent = _parent;
		_parent->childs.insert(_child);
	}
}



void Transform::Translate(Vector3 vec)
{
	Translate(vec.x, vec.y, vec.z);
}
void Transform::Translate(float x, float y, float z)
{
	local_position.x += x;
	local_position.y += y;
	local_position.z += z;
}
void Transform::Rotate(Quaternion quat)
{
	// 월드 회전 축 기준이면 회전쿼터니언 * 현재 쿼터니언 순, 로컬 회전 축 기준이면 반대
	// 근데 XMQuaternion 어쩌구 함수들 정의된 DirectXMath가 오른손좌표계를 써서 역순으로 곱한다.
	// 즉, XMMATH 함수에 현재쿼터니언 * 회전쿼터니언) 순으로 들어가야 월드 회전 축 기준이 된다;;;
	// 근데 Quaternion 함수를 쓰면 내부적으로 다시 바꿔서 넣게 되어있으므로 그대로 쓰면 됨
	local_rotation *= quat;
}
void Transform::Rotate(Vector3 vec)
{
	Rotate(vec.x, vec.y, vec.z);
}
void Transform::Rotate(float x, float y, float z)
{
	Quaternion other = Quaternion::ConvertFromEulerAngle(x, y, z, true);
	local_rotation *= other;
}
void Transform::RotateAtAxisByDegree(Vector3 axis, float degree)
{
	RotateAtAxisByRadian(axis, Math::Deg2Rad(degree));
}
void Transform::RotateAtAxisByRadian(Vector3 axis, float radian)
{
	Quaternion amount = Quaternion::ConvertFromAxisAngle(axis, radian);
	local_rotation *= amount;
}




void Transform::RotateLocalX(float x)
{
	Quaternion other = Quaternion::ConvertFromAxisAngle(Vector3::Right(), Math::Deg2Rad(x));
	local_rotation *= other;
}
void Transform::RotateLocalY(float y)
{
	Quaternion other = Quaternion::ConvertFromAxisAngle(Vector3::Up(), Math::Deg2Rad(y));
	local_rotation *= other;
}
void Transform::RotateLocalZ(float z)
{
	Quaternion other = Quaternion::ConvertFromAxisAngle(Vector3::Forward(), Math::Deg2Rad(z));
	local_rotation *= other;
}
void Transform::RotateWorldSpace(Vector3 euler)
{
	RotateWorldSpace(euler.x, euler.y, euler.z);
}
void Transform::RotateWorldSpace(float x, float y, float z)
{
	Quaternion quat_y = Quaternion::ConvertFromAxisAngle(Vector3::Up(), Math::Deg2Rad(y));
	Quaternion quat_x = Quaternion::ConvertFromAxisAngle(Vector3::Right(), Math::Deg2Rad(x));
	Quaternion quat_z = Quaternion::ConvertFromAxisAngle(Vector3::Forward(), Math::Deg2Rad(z));

	Quaternion world_rot = quat_y * quat_x * quat_z;
	local_rotation = world_rot * local_rotation;
}
void Transform::RotateWorldSpaceX(float x)
{
	Quaternion quat_x = Quaternion::ConvertFromAxisAngle(Vector3::Right(), Math::Deg2Rad(x));
	local_rotation = quat_x * local_rotation;
}
void Transform::RotateWorldSpaceY(float y)
{
	Quaternion quat_y = Quaternion::ConvertFromAxisAngle(Vector3::Up(), Math::Deg2Rad(y));
	local_rotation = quat_y * local_rotation;
}
void Transform::RotateWorldSpaceZ(float z)
{
	Quaternion quat_z = Quaternion::ConvertFromAxisAngle(Vector3::Forward(), Math::Deg2Rad(z));
	local_rotation = quat_z * local_rotation;
}
void Transform::RotateWorldSpaceByLocalX(float x)
{
	Vector3 local_x = Right();
	Quaternion local_quat = Quaternion::ConvertFromAxisAngle(local_x, Math::Deg2Rad(x));
	local_rotation = local_quat * local_rotation;
}
void Transform::RotateWorldSpaceByHorizontallyAlignedLocalX(float x)
{
	Vector3 local_x = Right();
	Vector3 world_x = Vector3::Right();
	Vector3 projected = Vector3(local_x.x, 0, local_x.z);

	Quaternion aligned_local_x_quat = Quaternion::ConvertFromAxisAngle(projected, Math::Deg2Rad(x));
	local_rotation = aligned_local_x_quat * local_rotation;
}













void Transform::ScaleMult(Vector3 vec)
{
	ScaleMult(vec.x, vec.y, vec.z);
}
void Transform::ScaleMult(float x, float y, float z)
{
	local_scale.x *= x;
	local_scale.y *= y;
	local_scale.z *= z;
}
void Transform::ScaleAdd(Vector3 vec)
{
	ScaleAdd(vec.x, vec.y, vec.z);
}
void Transform::ScaleAdd(float x, float y, float z)
{
	local_scale.x += x;
	local_scale.y += y;
	local_scale.z += z;
}


Vector3 Transform::Up()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Up().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}
Vector3 Transform::Right()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Right().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}
Vector3 Transform::Down()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Down().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}
Vector3 Transform::Left()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Left().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}
Vector3 Transform::Forward()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Forward().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}
Vector3 Transform::Back()
{
	Matrix rMat = Matrix::CreateFromQuaternion(local_rotation);
	XMVECTOR transformed = XMVector3TransformNormal(Vector3::Back().ToXMVECTOR(), rMat);
	Vector3 result;
	XMStoreFloat3(&result, transformed);
	return result;
}





//void Transform::EasyMove_MoveTo(Vector3 destination, float duration)
//{
//	Vector3 movement = destination - local_position;
//	EasyMove_MoveBy(movement, duration);
//}
//void Transform::EasyMove_MoveBy(Vector3 movement, float duration)
//{
//	Object* obj = GetOwner();
//	Vector3 movePerSec = movement / duration;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			// 람다는 기본적으로 외부 변수를 const로 캡쳐해온다. 그래서 mutable 안 써주면 Vector3 연산자 오버로딩 이용 못 함(non-const 함수기 때문에)
//			// mutable은 기본적으로 외부 변수를 람다식 내에서 수정할 수 있게 하는 녀석(const로 캡쳐하지 않는다는 의미인 듯). 단, 그렇다고 외부변수를 직접 수정하는 건 아니고 람다식 내부에서 새로 같은 이름의 변수를 만들어서 수정한다. 외부 변수를 수정하려면 주소로 가져와야 함
//			float dt = Time::GetDeltaTime();
//			obj->transform->Translate(movePerSec * dt);
//		}, true, duration, 1);
//}
//void Transform::EasyMove_RotateTo(Vector3 _rotation, float duration)
//{
//	Vector3 rt = _rotation - rotation;
//	EasyMove_RotateBy(rt, duration);
//}
//void Transform::EasyMove_RotateBy(Vector3 _rotation, float duration)
//{
//	Object* obj = GetOwner();
//	Vector3 rotatePerSec = _rotation / duration;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			float dt = Time::GetDeltaTime();
//			obj->transform->Rotate(rotatePerSec * dt);
//		}, true, duration, 1);
//}
//void Transform::EasyMove_ScaleTo(Vector3 _scale, float duration)
//{
//	Vector3 sc = _scale - scale;
//	EasyMove_ScaleBy(sc, duration);
//}
//void Transform::EasyMove_ScaleBy(Vector3 _scale, float duration)
//{
//	Object* obj = GetOwner();
//	Vector3 scalePerSec = _scale / duration;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			float dt = Time::GetDeltaTime();
//			obj->transform->ScaleAdd(scalePerSec * dt);
//		}, true, duration, 1);
//}
//
//// TimerFunctionManager.h 파일에도 적어놨지만, function으로 객체화하여 관리하는 람다식은 function이 새로 생성되지 않는 한 내부의 변수도 새로 생성되지 않는다. 즉, 람다식에서 값으로 캡쳐한 변수들은 사실상 함수 내부의 static변수처럼 변경내용을 유지하게 된다.
//void Transform::EasyMove_ShakeHorizontal(float magnitude, float duration, int frequency, bool startToRight, EasyMove_Type type, bool restore_transform_when_done)
//{
//	Object* obj = GetOwner();
//
//	Vector3 initPosition;
//	if (restore_transform_when_done == true) initPosition = obj->transform->GetPosition();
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
//	if (startToRight) dir = 1.f;
//	else dir = -1.f;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			if (lastUpdate == true && restore_transform_when_done == true)
//			{
//				obj->transform->SetPosition(initPosition);
//			}
//			else
//			{
//				if (type == EasyMove_Type::LinearShrink)
//				{
//					magnitude = init_magnitude * (maxRad - radian) / maxRad;
//				}
//				else if (type == EasyMove_Type::LinearGrow)
//				{
//					magnitude = init_magnitude * (2 * (radian / maxRad));
//				}
//
//				float dt = Time::GetDeltaTime();
//				obj->transform->Translate(std::cos(radian) * magnitude * dt * dir, 0, 0);
//				radian += radPerSecond * dt;
//			}
//		}, true, duration, 1);
//}
//void Transform::EasyMove_ShakeVertical(float magnitude, float duration, int frequency, bool startToDown, EasyMove_Type type, bool restore_transform_when_done)
//{
//	Object* obj = GetOwner();
//
//	Vector3 initPosition;
//	if (restore_transform_when_done == true) initPosition = obj->transform->GetPosition();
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
//	if (startToDown) dir = 1.f;
//	else dir = -1.f;
//
//	obj->AddTimerFunction([=](bool lastUpdate) mutable
//		{
//			if (lastUpdate == true && restore_transform_when_done == true)
//			{
//				obj->transform->SetPosition(initPosition);
//			}
//			else
//			{
//				if (type == EasyMove_Type::LinearShrink)
//				{
//					magnitude = init_magnitude * (maxRad - radian) / maxRad;
//				}
//				else if (type == EasyMove_Type::LinearGrow)
//				{
//					magnitude = init_magnitude * (2 * (radian / maxRad));
//				}
//
//				float dt = Time::GetDeltaTime();
//				obj->transform->Translate(0, std::cos(radian) * magnitude * dt * dir, 0);
//				radian += radPerSecond * dt;
//			}
//		}, true, duration, 1);
//}
//void Transform::EasyMove_ShakeScale(float magnitude, float duration, int frequency, bool startToUpscale, EasyMove_Type type, bool restore_transform_when_done)
//{
//	Object* obj = GetOwner();
//
//	Vector3 initScale;
//	if (restore_transform_when_done == true) initScale = obj->transform->GetScale();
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
//				obj->transform->SetScale(initScale);
//			}
//			else
//			{
//				if (type == EasyMove_Type::LinearShrink)
//				{
//					magnitude = init_magnitude * (maxRad - radian) / maxRad;
//				}
//				else if (type == EasyMove_Type::LinearGrow)
//				{
//					magnitude = init_magnitude * (2 * (radian / maxRad));
//				}
//
//				float dt = Time::GetDeltaTime();
//				obj->transform->ScaleAdd(std::cos(radian) * magnitude * dt * dir, std::cos(radian) * magnitude * dt * dir, 0);
//				radian += radPerSecond * dt;
//			}
//		}, true, duration, 1);
//}

Matrix Transform::GetWorldTransformMatrix()
{
	return world_transform_matrix;
}

Matrix Transform::GetLocalWorldTransformMatrix()
{
	return local_transform_matrix;
}

Vector3* Transform::_DEBUG_GET_POSITION_REFERENCE()
{
	return &local_position;
}

Quaternion* Transform::_DEBUG_GET_ROTATION_REFERENCE()
{
	return &local_rotation;
}

Vector3* Transform::_DEBUG_GET_SCALE_REFERENCE()
{
	return &local_scale;
}

void Transform::FindParent(unsigned long long parent_id)
{
	Scene* scene = GetOwner()->GetOwner();
	if (parent_id == 0)
	{
		SetParent(nullptr);
	}
	else
	{
		Object* papa = scene->GetObjectManager()->GetObjectByUID(parent_id);
		if (papa == nullptr)
		{
			parent = scene->GetRootTransform();
		}
		else
		{
			parent = papa->transform;
		}
	}
}

void Transform::FindChilds(std::vector<uint>& uids)
{
	Scene* scene = GetOwner()->GetOwner();
	for (unsigned long long child_uid : uids)
	{
		Object* cc = scene->GetObjectManager()->GetObjectByUID(child_uid);
		if (cc == nullptr) continue;
		childs.insert(cc->transform);
	}
}

DOGE_NAMESPACE_END