#include <string>
#include <iterator>
#include "Object.h"
#include "Scene.h"
#include "Script.h"
#include "Animator.h"
#include "Animator3D.h"
#include "TimerFunctionManager.h"
#include "ComponentManager.h"
#include "Transform.h"
#include "PhysicsActor.h"
#include "PhysicsScene.h"

#include "PlayerController.h"

#include "Core.h"
#include "PhysicsManager.h"
#include "PhysicsLayerManager.h"

DOGE_NAMESPACE_BEGIN

void Object::SetEnable(bool enable)
{
	this->enable = enable;
}
bool Object::GetEnable()
{
	//return enable;
	return GetParentEnable();
}
bool Object::GetParentEnable()
{
	if (transform->GetParent() == GetOwner()->GetRootTransform()) return enable;
	else if (enable == false) return false;
	else
	{
		if (transform->GetParent()->GetOwner()->enable == false) return false;
		return transform->GetParent()->GetOwner()->GetParentEnable();
	}
}
void Object::SetStarted(bool started)
{
	this->started = started;
}
bool Object::GetStarted()
{
	return started;
}
void Object::SetDestroy(bool destroy)
{
	this->destroy = destroy;
}
bool Object::GetDestroy()
{
	return destroy;
}
void Object::SetDontDestroyOnSceneChange(bool dontDestroy, bool initializeOnSceneChange, bool isRecursivelyToChild)
{
	this->dontDestroyOnSceneChange = dontDestroy;
	this->initializeOnSceneChange = initializeOnSceneChange;

	if (isRecursivelyToChild)
	{
		for (auto& item : *transform->GetChildsRaw())
		{
			item->GetOwner()->SetDontDestroyOnSceneChange(dontDestroy, initializeOnSceneChange, isRecursivelyToChild);
		}
	}
}
bool Object::GetDontDestroyOnSceneChange()
{
	return dontDestroyOnSceneChange;
}
void Object::SetInitializeOnSceneChange(bool initializeOnSceneChange)
{
	this->initializeOnSceneChange = initializeOnSceneChange;
}
bool Object::GetInitializeOnSceneChange()
{
	return initializeOnSceneChange;
}


void Object::SetDrawingPriority(int priority)
{
	drawingPriority = priority;
}
void Object::SetChildsDrawingPriority(int priority)
{
	for (auto child : *transform->GetChildsRaw())
	{
		child->GetOwner()->SetDrawingPriority(priority);
		child->GetOwner()->SetChildsDrawingPriority(priority);
	}
}
int Object::GetDrawingPriority()
{
	return drawingPriority;
}
void Object::InitializeObjectState()
{
	enable = true;
	started = false;
	destroy = false;
}



void Object::AwakeObject()
{
	Awake();
	// Script의 Awake는 Script 컴포넌트를 부착하는 순간 실행
}

void Object::StartObject()
{
	Start();
	started = true;

	auto& scripts = component_manager->GetScripts();
	for (int i = 0; i < scripts.size(); i++)
	{
		if (scripts[i]->started == true) continue;
		if (scripts[i]->enable == false) continue;
		scripts[i]->Start();
		scripts[i]->started = true;
	}
}
void Object::UpdateObject()
{
	Update();

	auto& scripts = component_manager->GetScripts();
	for (int i = 0; i < scripts.size(); i++)
	{
		if (scripts[i]->enable == false) continue;
		if (scripts[i]->started == false)
		{
			scripts[i]->Start();
			scripts[i]->started = true;
		}
		scripts[i]->Update();
	}

	// Animation ~ animator 내부에서 deltaTime 누적하므로 Update 안에서 해야 됨
	Animator3D* animator3D = GetComponent<Animator3D>();
	if (animator3D != nullptr && animator3D->enable == true)
	{
		animator3D->Update();
	}
	/*Animator* animator = GetComponent<Animator>();
	if (animator != nullptr && animator->isRunOnTime == true && animator->enable == true)
	{
		animator->UpdateFrameByTime();
	}*/
}
void Object::FixedUpdateObject()
{
	FixedUpdate();

	auto& scripts = component_manager->GetScripts();
	for (int i = 0; i < scripts.size(); i++)
	{
		if (scripts[i]->started == false) continue;
		if (scripts[i]->enable == false) continue;
		scripts[i]->FixedUpdate();
	}
}
void Object::LateUpdateObject()
{
	LateUpdate();

	auto& scripts = component_manager->GetScripts();
	for (int i = 0; i < scripts.size(); i++)
	{
		if (scripts[i]->started == false) continue;
		if (scripts[i]->enable == false) continue;
		scripts[i]->LateUpdate();
	}
}
void Object::OnDestroyObject()
{
	OnDestroy();

	auto& scripts = component_manager->GetScripts();
	for (int i = 0; i < scripts.size(); i++)
	{
		if (scripts[i]->started == false) continue;
		if (scripts[i]->enable == false) continue;
		scripts[i]->OnDestroy();
	}
}
//void Object::OnCollisionEnterObject(Collision& collision)
//{
//	OnCollisionEnter(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnCollisionEnter(collision);
//	}
//}
//void Object::OnCollisionStayObject(Collision& collision)
//{
//	OnCollisionStay(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnCollisionStay(collision);
//	}
//}
//void Object::OnCollisionExitObject(Collision& collision)
//{
//	OnCollisionExit(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnCollisionExit(collision);
//	}
//}
//
//void Object::OnTriggerEnterObject(Collision& collision)
//{
//	OnTriggerEnter(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnTriggerEnter(collision);
//	}
//}
//
//void Object::OnTriggerStayObject(Collision& collision)
//{
//	OnTriggerStay(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnTriggerStay(collision);
//	}
//}
//
//void Object::OnTriggerExitObject(Collision& collision)
//{
//	OnTriggerExit(collision);
//	for (int i = 0; i < scriptComponents.size(); i++)
//	{
//		if (scriptComponents[i]->started == false) continue;
//		if (scriptComponents[i]->enable == false) continue;
//		scriptComponents[i]->OnTriggerExit(collision);
//	}
//}





void Object::SetOwner(Scene* _scene)
{
	ownedScene = _scene;
}
Scene* Object::GetOwner() const
{
	return ownedScene;
}
void Object::ChangeName(std::string name)
{
	GetOwner()->GetObjectManager()->ChangeObjectName(this, name);
}
std::string Object::GetName()
{
	return name;
}

void Object::AddTag(std::string _tag)
{
	tags.insert(_tag);
}
void Object::RemoveTag(std::string_view _tag)
{
	tags.erase(_tag.data());
}
bool Object::CompareTag(std::string_view _tag)
{
	return tags.find(_tag.data()) != tags.end();
}

std::unordered_set<std::string>& Object::GetTags()
{
	return tags;
}


unsigned long long Object::GetUID()
{
	return transform->GetUID();
}

void Object::SetObjectLayer(ObjectLayer layer)
{
	this->object_layer = layer;
}

ObjectLayer Object::GetObjectLayer()
{
	return object_layer;
}




void Object::SetPhysicsLayer(uint slot_num)
{
	Core::GetInstance().GetPhysicsManager().SetPhysicsLayer(this, slot_num);
}

uint Object::GetPhysicsLayerSlot()
{
	return physics_layer;
}


TimerFunction* Object::AddTimerFunction(std::function<void(bool)> func, bool duration_mode, float time_para, int count_para)
{
	TimerFunctionManager* tfm = ownedScene->GetTimerFunctionManager();
	return tfm->RegisterTimerFunction(this, func, duration_mode, time_para, count_para);
}

TimerFunction* Object::AddRealTimeTimerFunction(std::function<void(bool)> func, bool duration_mode, float time_para, int count_para)
{
	TimerFunctionManager* tfm = ownedScene->GetTimerFunctionManager();
	return tfm->RegisterRealTimeTimerFunction(this, func, duration_mode, time_para, count_para);
}

void Object::Kill()
{
	GetOwner()->Destroy(this);
}

Object::Object()
{
	component_manager = new ComponentManager(this);
	transform = AddComponent<Transform>();
}

Object::~Object()
{
	ownedScene = nullptr;
	
	delete component_manager;
	
	SafeDelete(&physics_actor);
}

DOGE_NAMESPACE_END