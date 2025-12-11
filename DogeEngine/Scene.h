#pragma once
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <queue>
#include <string>
#include <memory>
#include "DogeDefines.h"
#include "Vector3.h"
#include "Object.h"
#include "PhysXFramework.h"
#include "Color.h"

#include "ObjectManager.h"


// Todo
// 1. 너무 복잡하고 난해하고 지나치게 많은 책임을 지니고 있다. 경량화좀 하자.

DOGE_NAMESPACE_BEGIN

class Camera;
class Transform;
class Rigidbody2D;
class MeshRenderer;

class TimerFunction;
class TimerFunctionManager;
class EventHandler;


class Scene
{
	friend class Core;
	friend class SceneManager;
	friend class ObjectManager;

protected:
	bool initialized = false;

	// 정렬과 순회를 위한 오브젝트 컨테이너. std::multiset은 정렬 조건상의 중복을 허용하는 레드-블랙 트리 구조로 완전 정렬 상태를 유지한다.
	// std::set에 포인터를 담으면 기본적으로 주소를 기준으로 정렬하지만, 별도의 정렬 조건 함수를 지정할 경우 해당 조건이 동일할 때 (주소가 다른 객체라도) 동일한 객체로 판단하고 담지 않는다는 점을 주의할 것. std::multiset은 이럴 때 쓰는 자료구조다.
	// <24-09-20> 카메라 기준 멀리 있는 반투명 오브젝트를 먼저 그리는 문제 때문에 방식 바꿈. 기존의 방식은 매 프레임 렌더링 시점에서의 재정렬이 불가능하므로, 대신 objects 목록은 일반 배열로 받고, update를 위해 objects를 순회할 때 각 Renderer 목록을 구한 다음, 거기서 불투명한 물체를 먼저 그리고, 그 뒤에 반투명한 물체를 정렬해서 멀리 있는 것부터 그리는 방식.
	// 아니다 Update 순서 추가한 순서로 호출하고 추가 삭제 Log(N)으로 해야되니까 multiset은 써야 할 듯. 대신 UID 기준으로만 정렬.

	ObjectManager* object_manager{ nullptr };

	TimerFunctionManager* timerFunctionManager{ nullptr };
	EventHandler* eventHandler{ nullptr };

	Transform root_transform; // uid 0번

	class PhysicsScene* physics_scene{ nullptr };

	// 루프 마지막에 죽일 놈들 리스트
	std::queue<Object*> death_note;

public:
	// transform
	Transform* GetRootTransform();

	Scene();
	virtual ~Scene();
public:
	Camera* mainCamera{ nullptr };
	Object* AddAndSetMainCameraObject(); // 너무 구림
public:
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddObject(std::string name, Vector3 position);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddObject(std::string name);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddObject(Vector3 position);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddObject();

	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddUIObject(std::string name, Vector3 position);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddUIObject(std::string name);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddUIObject(Vector3 position);
	template <typename T> requires std::is_base_of_v<Object, T>
	T* AddUIObject();

	// 프레임 진행중에 kill 플래그만 설정, 프레임 마지막에 실제로 제거
	void Destroy(Object* object);


	class PhysicsScene* GetPhysicsScene(){ return physics_scene; }


	bool GetInitState();
	void InitializeScene();
	EventHandler* GetEventHandler();
	TimerFunctionManager* GetTimerFunctionManager();
	ObjectManager* GetObjectManager() { return object_manager; }

	// 오버라이드 필수
	virtual void Initialize() abstract;

	void Update();
	void FixedUpdate();
	void PhysicsUpdate(float fixed_delta_time);
	void LateUpdate();
private:
	void WriteDeathNote(); // 프레임 마지막에 호출하여 죽일 놈들 죽이기

public:	

	// 오버라이드 가능
	virtual void OnLoseFocus() {} // 창의 포커스를 잃었을 때 (WM_KILLFOCUS)
	virtual void OnRecoverFocus() {} // 창의 포커스를 얻었을 때 (WM_SETFOCUS)
	virtual void OnEnterSizeMove() {} // 창의 제목표시줄을 잡고 이동시키거나 테두리를 잡고 크기를 바꾸기 시작했을 때 (WM_ENTERSIZEMOVE)
	virtual void OnExitSizeMove() {} // 창의 이동, 크기 변경 동작을 멈췄을 때 (WM_EXITSIZEMOVE)


	// --------------- Physics? -----------------
	/*void SimplePhysics(const std::vector<Rigidbody2D*>& bodies, const std::unordered_set<Collider2D*>& rbColliders, const std::unordered_set<Collider2D*>& allColliders);
	void PhysicsPhase1_SettleObjectPosition(const std::vector<Rigidbody2D*>& bodies);
	void PhysicsPhase2_CheckCollision(const std::vector<Rigidbody2D*>& bodies, const std::unordered_set<Collider2D*>& rbColliders, const std::unordered_set<Collider2D*>& allColliders);
	void Physics_RearrangePosition(Collider2D* rbCollider, Collider2D* other, bool rearrange_other_too = false);*/





	// ------------ DEBUG ---------------
	int culled_mesh_num{ 0 };







	// serialize
public:
	template <class Archive>
	void save(Archive& archive) const
	{
		archive();
	}
	template <class Archive>
	void load(Archive& archive)
	{
		archive();
	}
};







template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddObject(std::string name, Vector3 position)
{
	return object_manager->AddObject<T>(name, position);
}
template <typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddObject(std::string name)
{
	return object_manager->AddObject<T>(name);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddObject(Vector3 position)
{
	return object_manager->AddObject<T>(position);
}
template <typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddObject()
{
	return object_manager->AddObject<T>();
}


template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddUIObject(std::string name, Vector3 position)
{
	return object_manager->AddUIObject(name, position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddUIObject(std::string name)
{
	return object_manager->AddUIObject(name);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddUIObject(Vector3 position)
{
	return object_manager->AddUIObject(position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Scene::AddUIObject()
{
	return object_manager->AddUIObject();
}

DOGE_NAMESPACE_END

using Scene = DogeEngine::Scene;