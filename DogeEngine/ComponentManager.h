#pragma once
#include <type_traits>
#include <map>
#include <vector>
#include "DogeDefines.h"
#include "DebugManager.h"
#include "Component.h"

#include "Collider.h"
#include "Renderer.h"
#include "Script.h"

#include "Rigidbody.h"

// Memo
// 1. 중간 매개 타입으로 분기(Collider나 Renderer류 처럼)하고 싶은 경우, AddComponent, RemoveComponent에 각각 if constexpr 추가할 것.


DOGE_NAMESPACE_BEGIN

template <typename T>
concept IsComponent = std::is_base_of_v<Component, T> && !std::is_same_v<Component, T>;
template <typename T>
concept IsCollider = std::is_base_of_v<Collider, T> && !std::is_same_v<Collider, T>;
template <typename T>
concept IsRenderer = std::is_base_of_v<Renderer, T> && !std::is_same_v<Renderer, T>;
template <typename T>
concept IsScript = std::is_base_of_v<Script, T> && !std::is_same_v<Script, T>;

class ComponentManager
{
	// total
	std::map<std::string, std::vector<Component*>> components;

	// each
	std::vector<Script*> scripts;
	std::vector<Collider*> colliders;
	std::vector<Renderer*> renderers;

	uint next_component_uid{ 0 };

	class Object* owner{ nullptr };

public:
	ComponentManager(class Object* owner);
	~ComponentManager();

	template <typename T> requires IsComponent<T>
	T* AddComponent();

	template <typename T> requires IsComponent<T>
	T* GetComponent();
	template <typename T> requires IsComponent<T>
	std::vector<T*> GetComponents();

	/*template <typename T> requires IsComponent<T>
	bool RemoveComponent();*/

private:
	void OnAddCollider(class Collider* collider);
	void OnAddRigidbody(class Rigidbody* rb);


public:
	std::vector<Script*>& GetScripts() { return scripts; }
};








// Definitions

template<typename T> requires IsComponent<T>
inline T* ComponentManager::AddComponent()
{
	Component* comp = new T;
	comp->component_uid = next_component_uid++;
	comp->SetOwner(owner);
	std::string type_str = typeid(T).name();



	if (components[type_str].empty())
	{
		comp->OnFirstAttach();
	}
	else
	{
		comp->OnMultipleAttach();
	}
	comp->ComponentType = type_str;
	components[type_str].push_back(comp);



	// 중간 매개 타입 분기
	if constexpr (IsCollider<T>)
	{
		Collider* col = static_cast<Collider*>(comp);
		colliders.push_back(col);
		OnAddCollider(col);
	}
	else if constexpr (IsRenderer<T>)
	{
		renderers.push_back(static_cast<Renderer*>(comp));
	}
	else if constexpr (IsScript<T>)
	{
		scripts.push_back(static_cast<Script*>(comp));
	}



	// 특정 타입 분기
	if constexpr (std::is_same_v<Rigidbody, T>)
	{
		OnAddRigidbody(static_cast<Rigidbody*>(comp));
	}



	comp->Awake();
	return static_cast<T*>(comp);
}



template<typename T> requires IsComponent<T>
inline T* ComponentManager::GetComponent()
{
	// Script류는 polymorphic 방식으로도 찾아보고 기정의된 엔진 컴포넌트는 그냥 바로 찾는다.
	if constexpr (IsScript<T>)
	{
		std::string type_str = typeid(T).name();
		if (components[type_str].empty())
		{
			T* t{ nullptr };
			for (auto* script : scripts)
			{
				t = dynamic_cast<T*>(script);
				if (t != nullptr) return t;
			}
			return nullptr;
		}
		else
		{
#ifdef _DEBUG
			if (components[type_str].size() > 1)
			{
				Debug::LogDebug("There are more than one components but you trying to get one of them.");
			}
#endif
			return static_cast<T*>(components[type_str][0]);
		}
	}
	// Collider에 대한 호출은 모든 콜라이더가 대상이 된다.
	else if constexpr (std::is_same_v<Collider, T>)
	{
		if (colliders.size() > 0)
		{
#ifdef _DEBUG
			if (colliders.size() > 1)
			{
				Debug::LogDebug("There are more than one components but you trying to get one of them.");
			}
#endif
			return colliders[0];
		}
		return nullptr;
	}
	else
	{
		std::string type_str = typeid(T).name();
		if (components[type_str].empty())
		{
			return nullptr;
		}
		else
		{
#ifdef _DEBUG
			if (components[type_str].size() > 1)
			{
				Debug::LogDebug("There are more than one components but you trying to get one of them.");
			}
#endif
			return static_cast<T*>(components[type_str][0]);
		}
	}
}

template<typename T> requires IsComponent<T>
inline std::vector<T*> ComponentManager::GetComponents()
{
	// Script류는 polymorphic 방식으로도 찾아보고 기정의된 엔진 컴포넌트는 그냥 바로 찾는다.
	if constexpr (IsScript<T>)
	{
		std::vector<T*> result;
		std::string type_str = typeid(T).name();
		if (components[type_str].empty())
		{
			for (auto* script : scripts)
			{
				T* t = dynamic_cast<T*>(script);
				if (t != nullptr) result.push_back(t);
			}
			return result;
		}
		else
		{
			for (auto* c : components[type_str])
			{
				result.push_back(static_cast<T*>(c));
			}
			return result;
		}
	}
	// Collider에 대한 호출은 모든 콜라이더가 대상이 된다.
	else if constexpr (std::is_same_v<Collider, T>)
	{
		return colliders;
	}
	else
	{
		std::string type_str = typeid(T).name();
		if (components[type_str].empty())
		{
			return {};
		}
		else
		{
			std::vector<T*> result;
			for (auto* c : components[type_str])
			{
				result.push_back(static_cast<T*>(c));
			}
			return result;
		}
	}
}



//template<typename T> requires IsComponent<T>
//inline bool ComponentManager::RemoveComponent()
//{
//	if constexpr (IsCollider<T>)
//	{
//
//	}
//	else if constexpr (IsRenderer<T>)
//	{
//
//	}
//	else if constexpr (IsScript<T>)
//	{
//
//	}
//	else
//	{
//
//	}
//}


DOGE_NAMESPACE_END

