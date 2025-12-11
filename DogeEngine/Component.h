#pragma once
#include <string>
#include <string_view>
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class Object;
class Scene;

class Component
{
	friend class Object;
	friend class ComponentManager;

	Object* ownedObject;
	std::string ComponentType;
	unsigned int component_uid; // 오브젝트마다 개별적으로 매겨짐
public:
	bool enable = true;
protected: // 부모의 생성자를 호출하려면 최소 protected로 정의해야 함을 명심
	Component() {}
public:
	virtual ~Component()
	{
		ownedObject = nullptr;
	}

	void SetComponentEnable(bool enable);

	void SetOwner(Object* _obj);

	Object* GetOwner() const;
	template<class T = Object>
	T* GetOwner() const { return (T*)GetOwner(); }

	// 임시 제거
	/*Scene* GetOwnedScene() const;
	template<class T = Scene>
	T* GetOwnedScene() const { return (T*)GetOwnedScene(); }*/

	int GetComponentUID();
	std::string_view GetComponentType();



	// 컴포넌트 생성 후 호출
	virtual void Awake() {}

	// Awake보다 먼저 호출됨
	virtual void OnFirstAttach() {}
	virtual void OnMultipleAttach() {}
};

DOGE_NAMESPACE_END