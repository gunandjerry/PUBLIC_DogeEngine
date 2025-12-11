#include "EventManager.h"
#include "EventHandler.h"
#include "Object.h"
#include "Scene.h"

DOGE_NAMESPACE_BEGIN

void EventManager::AddEventListener(EventType type, std::function<void()> func)
{
	EventHandler* eventHandler = GetOwner()->GetOwner()->GetEventHandler();

	if (type == EventType::ClickDown)
	{
		eventHandler->RegisterClickDownEventListener(GetOwner(), func);
	}
	else if (type == EventType::RightClickDown)
	{
		eventHandler->RegisterRightClickDownEventListener(GetOwner(), func);
	}
	else if (type == EventType::ClickUp)
	{
		eventHandler->RegisterClickUpEventListener(GetOwner(), func);
	}
	else if (type == EventType::RightClickUp)
	{
		eventHandler->RegisterRightClickUpEventListener(GetOwner(), func);
	}
}

DOGE_NAMESPACE_END