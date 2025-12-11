#pragma once
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>
#include "DogeDefines.h"
#include "Component.h"
#include "Collision.h"
#include "Vector3.h"
#include "BoxCollider2D.h"
#include "CircleCollider2D.h"
#include "Rigidbody.h"
#include "BoxCollider.h"
#include "SphereCollider.h"
#include "TerrainCollider.h"
#include "CapsuleCollider.h"
#include "Transform.h"
#include "Script.h"
#include "DebugManager.h"
#include "Matrix.h"
#include "CollisionInfo.h"
#include "ComponentManager.h"


// Memo
// 1. PhysicsActor의 동작 과정
//	(1) 오브젝트를 생성하면 PhysicsActor는 nullptr로 둔다.
//	(2) Rigidbody를 통한 이동 혹은 콜라이더나 리지드바디가 추가되는 순간 상태를 체크해서 최초로 필요한 순간에 Actor를 추가한다. (ex: 리지드바디를 추가함 -> rigidDynamic 추가 / 콜라이더를 추가함, 근데 리지드바디는 없음 -> rigidStatic 추가)
//	(3) 
// 아니면 그냥 StartObject에서 Start() 호출한 다음 Actor 생성할까?

// Todo
// 1. 너무 복잡하고 난해하고 지나치게 많은 책임을 지니고 있다. 경량화좀 하자.
// 2. cereal 직렬화 도입중.

DOGE_NAMESPACE_BEGIN

class TimerFunction;
class Physics;
class Transform;

enum class ObjectLayer { Object, UI };

class Object
{
	friend Scene;
	friend class PhysicsManager;
	friend class ComponentManager;
	friend class ObjectManager;
	friend class PlayerController;

	std::string name;

	std::unordered_set<std::string> tags;
	Scene* ownedScene;
	ObjectLayer object_layer;
	uint physics_layer{ 0 };

	class PhysicsActor* physics_actor{ nullptr };
	ComponentManager* component_manager{ nullptr };

	bool enable = true;
	bool started = false; // 루프 중간에 추가된 오브젝트가 초기화되지 않았는데 다른 함수를 호출하지 않도록 체크해줘야 한다.
	bool destroy = false;
	bool dontDestroyOnSceneChange = false;
	bool initializeOnSceneChange = false;
	int drawingPriority = 0;
public:
	Transform* transform{ nullptr };

	void SetEnable(bool enable);
	bool GetEnable();
	bool GetParentEnable();
	void SetStarted(bool initialized);
	bool GetStarted();
	void SetDestroy(bool destroy);
	bool GetDestroy();
	void SetDontDestroyOnSceneChange(bool dontDestroy, bool initializeOnSceneChange = false, bool isRecursivelyToChild = true);
	bool GetDontDestroyOnSceneChange();
	void SetInitializeOnSceneChange(bool initializeOnSceneChange);
	bool GetInitializeOnSceneChange();



	class PhysicsActor* GetPhysicsActor() { return physics_actor; }
	


public:
	void SetDrawingPriority(int priority);
	// 자식들의 drawing priority를 재귀적으로 설정합니다.
	void SetChildsDrawingPriority(int priority);
	int GetDrawingPriority();

	void InitializeObjectState();

	// 스크립트 컴포넌트 때문에 Start, Update, FixedUpdate, LateUpdate, OnCollision 전부 Object의 멤버함수로 이동해서 동작하는 걸로
	void AwakeObject();
	void StartObject();
	void UpdateObject();
	void FixedUpdateObject();
	void LateUpdateObject();
	void OnDestroyObject();

	/*void OnCollisionEnterObject(Collision& collision);
	void OnCollisionStayObject(Collision& collision);
	void OnCollisionExitObject(Collision& collision);

	void OnTriggerEnterObject(Collision& collision);
	void OnTriggerStayObject(Collision& collision);
	void OnTriggerExitObject(Collision& collision);*/



	void SetOwner(Scene* _scene);
	Scene* GetOwner() const;
	template<class T = Scene>
	T* GetOwner() const { return (T*)GetOwner(); }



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



	void ChangeName(std::string name);
	std::string GetName();

	void AddTag(std::string tag);
	void RemoveTag(std::string_view tag);
	bool CompareTag(std::string_view tag);
	std::unordered_set<std::string>& GetTags();

	unsigned long long GetUID();
	void SetObjectLayer(ObjectLayer layer);
	ObjectLayer GetObjectLayer();
	void SetPhysicsLayer(uint slot_num);
	uint GetPhysicsLayerSlot();


public:
	template <typename T> requires IsComponent<T>
	T* AddComponent();
	
	template <typename T> requires IsComponent<T>
	T* GetComponent();

	template <typename T> requires IsComponent<T>
	std::vector<T*> GetComponents();



public:
	TimerFunction* AddTimerFunction(std::function<void(bool)> func, bool duration_mode, float time_para, int count_para);
	TimerFunction* AddRealTimeTimerFunction(std::function<void(bool)> func, bool duration_mode, float time_para, int count_para);


	virtual void Awake() {}
	virtual void Start() {}
	virtual void Draw() {}
	virtual void Update() {}
	virtual void FixedUpdate() {}
	virtual void LateUpdate() {}
	virtual void OnDestroy() {}

	// DontDestroyOnSceneChange 오브젝트에게만 호출됨
	virtual void AfterSceneChange() {}
	virtual void BeforeSceneChange() {}

	virtual void OnCollisionEnter(CollisionInfo& info) {}
	virtual void OnCollisionStay(CollisionInfo& info) {}
	virtual void OnCollisionExit(CollisionInfo& info) {}

	virtual void OnTriggerEnter(CollisionInfo& info) {}
	virtual void OnTriggerStay(CollisionInfo& info) {}
	virtual void OnTriggerExit(CollisionInfo& info) {}

	// 죽을 때 자식들이랑 동반자살
	void Kill();

protected:
	Object();
public:
	virtual ~Object();






	// serialize
public:
	template <class Archive>
	void serialize(Archive& archive)
	{
		archive(name, tags, object_layer, enable, started, destroy, dontDestroyOnSceneChange, initializeOnSceneChange, drawingPriority, *transform);
	}
};




template<typename T> requires IsComponent<T>
inline T* Object::AddComponent()
{
	return component_manager->AddComponent<T>();
}

template<typename T> requires IsComponent<T>
inline T* Object::GetComponent()
{
	return component_manager->GetComponent<T>();
}

template<typename T> requires IsComponent<T>
inline std::vector<T*> Object::GetComponents()
{
	return component_manager->GetComponents<T>();
}





// 외부에서 템플릿 메서드를 호출하는 문법이 상당히 희안함
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddObject(std::string name, Vector3 position)
{
	return GetOwner()->template AddObject<T>(name, position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddObject(std::string name)
{
	return GetOwner()->template AddObject<T>(name);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddObject(Vector3 position)
{
	return GetOwner()->template AddObject<T>(position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddObject()
{
	return GetOwner()->template AddObject<T>();
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddUIObject(std::string name, Vector3 position)
{
	return GetOwner()->template AddUIObject<T>(name, position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddUIObject(std::string name)
{
	return GetOwner()->template AddUIObject<T>(name);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddUIObject(Vector3 position)
{
	return GetOwner()->template AddUIObject<T>(position);
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* Object::AddUIObject()
{
	return GetOwner()->template AddUIObject<T>();
}



DOGE_NAMESPACE_END

using Object = DogeEngine::Object;