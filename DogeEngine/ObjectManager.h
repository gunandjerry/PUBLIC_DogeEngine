#pragma once
#include "DogeDefines.h"
#include "Object.h"
#include <set>
#include <queue>
#include <string>
#include <vector>
#include "Vector3.h"
#include "Matrix.h"

// Memo
// 1. Update에서 매번 오브젝트 목록을 복사하는 건 비용이 크므로 그냥 참조한다.
//	그럼 Update 중에 오브젝트가 추가되거나 삭제되는 경우, 반복자가 손상될 수 있음
//	-> 따라서 오브젝트 추가의 경우 add queue에 넣어놓고 업데이트가 끝난 뒤에 씬에 추가하거나, 오브젝트 삭제의 경우 enable만 꺼놨다가 씬 루프의 마지막에 제거한다.
//	-> Update에서 오브젝트를 추가하자마자 같은 함수 안에서 혹은 다른 오브젝트의 같은 Update 안에서 GetObject류 검색을 사용하면 문제가 생기지만, 같은 함수 안에서는 검색을 할 이유가 없고
//	-> 다른 오브젝트의 같은 Update 안에서도 다음 프레임부터 검색되도록 하는 게 원칙적으로 맞는 것 같다.

DOGE_NAMESPACE_BEGIN

class ObjectManager
{
	friend class Scene;

	// 씬 루트 트랜스폼이 0번. 추가되는 오브젝트는 1번부터.
	unsigned int nextObjectID{ 1 };
	class Scene* owner{ nullptr };

	// 씬 추가 전 대기
	std::queue<Object*> wait_for_add_to_queue;

	// 고유번호
	std::map<unsigned long long, Object*> objects;
	// 이름으로 검색
	std::unordered_map<std::string, std::vector<Object*>> objects_by_name;

public:
	ObjectManager(Scene* owner) : owner(owner) {}
	~ObjectManager();



public:
	void AddWaitingObjectsToScene();
private:
	template <typename T> requires std::is_base_of_v<Object, T>
	T* _AddObject(std::string name, Vector3 position, ObjectLayer layer);
public:
	void SetRootTransformParent(Object* obj);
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


	void AddExistingObject(Object* object);
	void DestroyObject(Object* object);

	void ChangeObjectName(Object* obj, std::string name);


public:
	void UpdateWorldTransform();
private:
	void UpdateWorldTransformRecursively(Transform* transform, Matrix parent_matrix);


public:
	std::vector<Object*> GetEnableObjectsVector();
	std::vector<Object*> GetDontDestroyOnSceneChangeObjects();
	std::map<unsigned long long, Object*>& GetObjects() { return objects; }


public:
	Object* GetObjectByName(std::string_view name);
	template <typename T>
	T* GetObjectByName(std::string_view name)
	{
		return static_cast<T*>(GetObjectByName(name));
	}

	std::vector<Object*> GetObjectsByName(std::string_view name); // 이름이 같은 오브젝트를 모두 가져옵니다.
	template <typename T>
	std::vector<T*> GetObjectsByName(std::string_view name) // 이름이 같은 오브젝트를 모두 가져옵니다.
	{
		std::vector<Object*> objs = GetObjectsByName(name);
		std::vector<T*> modified;
		modified.reserve(objs.size());

		for (Object* obj : objs)
		{
			modified.push_back(static_cast<T*>(obj));
		}
		return modified;
	}

	Object* GetObjectByTag(std::string_view tag);
	std::vector<Object*> GetObjectsByTag(std::string_view tag);

	Object* GetObjectByUID(unsigned long long uid);
};





template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::_AddObject(std::string name, Vector3 position, ObjectLayer layer)
{
	T* obj = new T;

	// objects
	obj->SetOwner(owner);
	obj->SetObjectLayer(layer);

	obj->name = name;
	obj->transform->uid = nextObjectID++;
	obj->transform->SetPosition(position);
	SetRootTransformParent(obj);

	obj->AwakeObject();

	wait_for_add_to_queue.push(obj);

	return obj;
}

template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddObject(std::string name, Vector3 position)
{
	T* obj = _AddObject<T>(name, position, ObjectLayer::Object);

	return obj;
}
template <typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddObject(std::string name)
{
	T* obj = _AddObject<T>(name, Vector3(0, 0, 0), ObjectLayer::Object);

	return obj;
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddObject(Vector3 position)
{
	std::string name;
	name = "obj" + std::to_string(nextObjectID);
	T* obj = _AddObject<T>(name, position, ObjectLayer::Object);

	return obj;
}
template <typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddObject()
{
	std::string name;
	name = "obj" + std::to_string(nextObjectID);
	T* obj = _AddObject<T>(name, Vector3(0, 0, 0), ObjectLayer::Object);

	return obj;
}


template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddUIObject(std::string name, Vector3 position)
{
	T* obj = _AddObject<T>(name, position, ObjectLayer::UI);

	return obj;
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddUIObject(std::string name)
{
	T* obj = _AddObject<T>(name, Vector3(0, 0, 0), ObjectLayer::UI);

	return obj;
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddUIObject(Vector3 position)
{
	std::string name;
	name = "uielement" + std::to_string(nextObjectID);
	T* obj = _AddObject<T>(name, position, ObjectLayer::UI);

	return obj;
}
template<typename T> requires std::is_base_of_v<Object, T>
inline T* ObjectManager::AddUIObject()
{
	std::string name;
	name = "uielement" + std::to_string(nextObjectID);
	T* obj = _AddObject<T>(name, Vector3(0, 0, 0), ObjectLayer::UI);

	return obj;
}

DOGE_NAMESPACE_END