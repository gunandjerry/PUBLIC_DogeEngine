#include "ObjectManager.h"
#include "Transform.h"
#include "Scene.h"

DOGE_NAMESPACE_BEGIN

ObjectManager::~ObjectManager()
{
	for (auto iter = objects.begin(); iter != objects.end(); ++iter)
	{
		Object* obj = (*iter).second;
		if (obj->GetDontDestroyOnSceneChange() == true) continue;
		obj->OnDestroy();
		delete obj;
	}
}

void ObjectManager::AddWaitingObjectsToScene()
{
	while (!wait_for_add_to_queue.empty())
	{
		Object* obj = wait_for_add_to_queue.front();
		wait_for_add_to_queue.pop();

		objects.insert(std::pair<unsigned long long, Object*>(obj->transform->uid, obj));
		objects_by_name[obj->name].push_back(obj);
	}
}

void ObjectManager::SetRootTransformParent(Object* obj)
{
	obj->transform->SetParent(owner->GetRootTransform());
}

void ObjectManager::AddExistingObject(Object* obj)
{
	obj->transform->uid = nextObjectID++;
	obj->ownedScene = owner;

	objects.insert(std::pair<unsigned long long, Object*>(obj->GetUID(), obj));
	objects_by_name[obj->name].push_back(obj);
}

void ObjectManager::DestroyObject(Object* object)
{
	object->OnDestroyObject();

	objects.erase(object->GetUID());
	objects_by_name[object->name].erase(std::remove(objects_by_name[object->name].begin(), objects_by_name[object->name].end(), object), objects_by_name[object->name].end());
	if (objects_by_name[object->name].empty())
	{
		objects_by_name.erase(object->name);
	}

	delete object;
}

void ObjectManager::ChangeObjectName(Object* obj, std::string name)
{
	objects_by_name[obj->name].erase(std::remove(objects_by_name[obj->name].begin(), objects_by_name[obj->name].end(), obj), objects_by_name[obj->name].end());
	obj->name = name;
	objects_by_name[name].push_back(obj);
}


void ObjectManager::UpdateWorldTransform()
{
	Matrix identity{};
	for (Transform* child : owner->root_transform.childs)
	{
		UpdateWorldTransformRecursively(child, identity);
	}
}

void ObjectManager::UpdateWorldTransformRecursively(Transform* transform, Matrix parent_matrix)
{
	Matrix sMat = Matrix::CreateScale(transform->local_scale);
	Matrix rMat = Matrix::CreateFromQuaternion(transform->local_rotation);
	Matrix tMat = Matrix::CreateTranslation(transform->local_position);
	transform->local_transform_matrix = sMat * rMat * tMat;
	transform->parent_world_transform_matrix = parent_matrix;
	transform->world_transform_matrix = transform->local_transform_matrix * parent_matrix;

	for (Transform* child : transform->childs)
	{
		UpdateWorldTransformRecursively(child, transform->world_transform_matrix);
	}
}

std::vector<Object*> ObjectManager::GetEnableObjectsVector()
{
	std::vector<Object*> valid_objects;
	valid_objects.reserve(objects.size());

	for (auto& p : objects)
	{
		Object* obj = p.second;
		if (obj->GetParentEnable() == false || obj->GetStarted() == false) continue;
		valid_objects.push_back(obj);
	}

	return valid_objects;
}

std::vector<Object*> ObjectManager::GetDontDestroyOnSceneChangeObjects()
{
	std::vector<Object*> targets;
	for (auto& p : objects)
	{
		Object* obj = p.second;
		if (obj->GetDontDestroyOnSceneChange() == true)
		{
			targets.push_back(obj);
		}
	}

	return targets;
}

Object* ObjectManager::GetObjectByTag(std::string_view tag)
{
	for (auto iter = objects.begin(); iter != objects.end(); ++iter)
	{
		Object* obj = (*iter).second;
		if (obj->CompareTag(tag.data()) == true) return obj;
	}
	return nullptr;
}

std::vector<Object*> ObjectManager::GetObjectsByTag(std::string_view tag)
{
	std::vector<Object*> result;
	for (auto iter = objects.begin(); iter != objects.end(); ++iter)
	{
		Object* obj = (*iter).second;
		if (obj->CompareTag(tag.data()) == true)
		{
			result.push_back(obj);
		}
	}
	return result;
}

Object* ObjectManager::GetObjectByUID(unsigned long long uid)
{
	if (auto iter = objects.find(uid); iter != objects.end())
	{
		return (*iter).second;
	}
	return nullptr;
}

Object* ObjectManager::GetObjectByName(std::string_view name)
{
	if (auto iter = objects_by_name.find(name.data()); iter != objects_by_name.end())
	{
		if ((*iter).second.empty()) return nullptr;
		return (*iter).second[0];
	}

	return nullptr;
}

std::vector<Object*> ObjectManager::GetObjectsByName(std::string_view name)
{
	if (auto iter = objects_by_name.find(name.data()); iter != objects_by_name.end())
	{
		if ((*iter).second.empty()) return {};
		return (*iter).second;
	}

	return {};
}

DOGE_NAMESPACE_END