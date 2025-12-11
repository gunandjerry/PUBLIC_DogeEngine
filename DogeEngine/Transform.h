#pragma once
#include <unordered_set>
#include <vector>
#include "DogeDefines.h"
#include "SerializeFramework.h"
#include "Component.h"
#include "Vector3.h"
#include "Quaternion.h"
#include "Matrix.h"

// Memo
// 1. 오브젝트 고유 번호는 Transform이 관리한다.


DOGE_NAMESPACE_BEGIN

enum class EasyMove_Type { Linear, LinearShrink, LinearGrow };

// 렌더링시 사용하는 월드 모델링 행렬은 매 프레임 Scene의 RootTransform으로부터 갱신됨
// 그러나 특정 오브젝트의 월드 좌표를 구할 땐 그 오브젝트부터 거꾸로 올라가며 수동으로 구하는 것이 나을 듯


class Transform : public Component
{
	friend class Core;
	friend class Scene;
	friend class ObjectManager;

	unsigned long long uid{ 0 };

	Vector3 local_position{ 0, 0, 0 };
	Quaternion local_rotation{ 0, 0, 0, 1 };
	Vector3 local_scale{ 1, 1, 1 };

	// 지금은 렌더링할 때만 쓰는 행렬
	// 매 프레임 업데이트가 끝나고 그리기 전 Scene의 RootTransform으로부터 재귀적으로 내려가며 갱신
	Matrix world_transform_matrix{}; // 본인의 월드 행렬
	Matrix parent_world_transform_matrix{}; // 부모의 월드 행렬
	Matrix local_transform_matrix{}; // 부모 기준 나의 로컬 행렬

	Transform* parent{ nullptr };
	std::unordered_set<Transform*> childs;
public:
	~Transform();

	unsigned long long GetUID() { return uid; }

	// 월드 좌표를 반환합니다.
	Vector3 GetPosition() const;
	// 부모로부터의 상대좌표를 반환합니다.
	Vector3 GetLocalPosition() const;
	void SetPosition(Vector3 vec);
	void SetPosition(float x, float y, float z);
	void SetPositionX(float x);
	void SetPositionY(float y);
	void SetPositionZ(float z);

	// 부모의 회전까지 가산한 결과값을 반환합니다.
	Quaternion GetRotation() const;
	// 자식의 회전값만 반환합니다.
	Quaternion GetLocalRotation() const;
	void SetRotation(Quaternion quat);
	void SetRotation(float x, float y, float z, float w);
	// 월드 X, Y, Z 축 기준(Z->X->Y순 곱) 오일러 각(도) 회전으로 초기화
	void SetRotationEuler(Vector3 degree);
	// 월드 X, Y, Z 축 기준(Z->X->Y순 곱) 오일러 각(도) 회전으로 초기화
	void SetRotationEuler(float degree_x, float degree_y, float degree_z);

	// 부모의 스케일까지 가산한 결과값을 반환합니다.
	Vector3 GetScale() const;
	// 자식의 스케일만 반환합니다.
	Vector3 GetLocalScale() const;
	void SetScale(Vector3 vec);
	void SetScale(float x, float y, float z);
	void SetScaleX(float x);
	void SetScaleY(float y);
	void SetScaleZ(float z);

	// 공사중...
	/*void LookAt(Transform* other);
	void LookAt(Vector3 position);*/

	Transform* GetParent() const;
	void SetParent(Transform* parent = nullptr);
	std::vector<Transform*> GetChilds();
	std::unordered_set<Transform*>* GetChildsRaw();
	// void SetChild(Transform* child); // 이게 왜 필요해

private:
	void MakeRelationship(Transform* _parent, Transform* _child);
public:

	void Translate(Vector3);
	void Translate(float x, float y, float z);
	// 쿼터니언 간의 단순 곱연산 -> 회전값 더하기
	void Rotate(Quaternion quat);
	// 로컬 X, Y, Z 축 기준 오일러 각(도)만큼 회전
	void Rotate(Vector3 euler_degree);
	// 로컬 X, Y, Z 축 기준 오일러 각(도)만큼 회전
	void Rotate(float euler_degree_x, float euler_degree_y, float euler_degree_z);
	// 특정 로컬 회전 축 기준 radian만큼 회전
	void RotateAtAxisByRadian(Vector3 axis, float radian);
	// 특정 로컬 회전 축 기준 degree만큼 회전
	void RotateAtAxisByDegree(Vector3 axis, float degree);



	// --------- 작성중 -----------
	void RotateLocalX(float x);
	void RotateLocalY(float y);
	void RotateLocalZ(float z);
	// 월드 축 기준 회전 - test
	void RotateWorldSpace(Vector3 euler);
	void RotateWorldSpace(float x, float y, float z);
	void RotateWorldSpaceX(float x);
	void RotateWorldSpaceY(float y);
	void RotateWorldSpaceZ(float z);
	// Z축 회전이 없는 카메라의 회전용. 로컬 X축을 월드 공간상의 축으로 삼아서 회전시킨다.
	void RotateWorldSpaceByLocalX(float x);
	// 테스트용. 로컬 X축을 ZX 평면에 투영(Y=0)하여 이를 월드 공간 축으로 사용해 회전시킨다.
	// Z축 회전이 있는 카메라의 X축 회전에 사용 가능
	void RotateWorldSpaceByHorizontallyAlignedLocalX(float x);







	void ScaleMult(Vector3);
	void ScaleMult(float x, float y, float z);
	void ScaleAdd(Vector3);
	void ScaleAdd(float x, float y, float z);

	// 로컬 좌표계 기준 상하좌우 (부모 고려 x)
	Vector3 Up();
	Vector3 Right();
	Vector3 Down();
	Vector3 Left();
	Vector3 Forward();
	Vector3 Back();


	// 공사중....
	//// Easy Animation
	//// destination까지 등속 이동
	//void EasyMove_MoveTo(Vector3 destination, float duration);
	//// movement만큼 등속 이동
	//void EasyMove_MoveBy(Vector3 movement, float duration);
	//// rotation까지 등속 회전
	//void EasyMove_RotateTo(Vector3 rotation, float duration);
	//// rotation만큼 등속 회전
	//void EasyMove_RotateBy(Vector3 rotation, float duration);
	//// scale까지 등속 스케일
	//void EasyMove_ScaleTo(Vector3 scale, float duration);
	//// scale만큼 등속 스케일
	//void EasyMove_ScaleBy(Vector3 scale, float duration);

	//// magnitude: 이동 거리, duration: 지속 시간, frequency: 초당 왕복 횟수
	//// frequency가 0이하일 경우 약 0.05초당 1회 왕복으로 설정
	//void EasyMove_ShakeHorizontal(float magnitude, float duration, int frequency = 0, bool startToRight = true, EasyMove_Type type = EasyMove_Type::Linear, bool restore_transform_when_done = false);
	//// magnitude: 이동 거리, duration: 지속 시간, frequency: 초당 왕복 횟수
	//// frequency가 0이하일 경우 약 0.05초당 1회 왕복으로 설정
	//void EasyMove_ShakeVertical(float magnitude, float duration, int frequency = 0, bool startToDown = true, EasyMove_Type type = EasyMove_Type::Linear, bool restore_transform_when_done = false);
	//// magnitude: 이동 거리, duration: 지속 시간, frequency: 초당 왕복 횟수
	//// frequency가 0이하일 경우 약 0.05초당 1회 왕복으로 설정
	//void EasyMove_ShakeScale(float magnitude, float duration, int frequency = 0, bool startToUpscale = true, EasyMove_Type type = EasyMove_Type::Linear, bool restore_transform_when_done = false);


	// 매 프레임 Draw 전에 재귀적으로 내려가면서 갱신
	Matrix GetWorldTransformMatrix();
	Matrix GetLocalWorldTransformMatrix();


	// debug
public:
	Vector3* _DEBUG_GET_POSITION_REFERENCE();
	Quaternion* _DEBUG_GET_ROTATION_REFERENCE();
	Vector3* _DEBUG_GET_SCALE_REFERENCE();




	// serialize
public:
	template <class Archive>
	void save(Archive& archive) const
	{
		uint parent_id{ 0 };

		// 이럴 수가 없긴 한데 일단 예외처리로
		if (parent == nullptr)
		{
			parent_id = 0;
		}
		else
		{
			parent_id = parent->uid;
		}

		std::vector<uint> child_ids;
		for (Transform* child : childs)
		{
			child_ids.push_back(child->uid);
		}

		archive(local_position, local_rotation, local_scale, world_transform_matrix, parent_id, child_ids);
	}
	template <class Archive>
	void load(Archive& archive)
	{
		uint parent_id{ 0 };
		std::vector<uint> child_ids;

		archive(local_position, local_rotation, local_scale, world_transform_matrix, parent_id, child_ids);

		// 부모 찾기
		FindParent(parent_id);

		// 자식 찾기
		FindChilds(child_ids);
	}
private:
	void FindParent(unsigned long long parent_id);
	void FindChilds(std::vector<uint>& uids);
};

DOGE_NAMESPACE_END

using Transform = DogeEngine::Transform;