#include "Component.h"
#include "Object.h"

DOGE_NAMESPACE_BEGIN

void Component::SetComponentEnable(bool enable)
{
	this->enable = enable;
}

void Component::SetOwner(Object* _obj)
{
	ownedObject = _obj;
}
Object* Component::GetOwner() const
{
	return ownedObject;
}
//Scene* Component::GetOwnedScene() const
//{
//	return ownedObject->GetOwner();
//}

int Component::GetComponentUID()
{
	return component_uid;
}

std::string_view Component::GetComponentType()
{
	return ComponentType;
}

DOGE_NAMESPACE_END