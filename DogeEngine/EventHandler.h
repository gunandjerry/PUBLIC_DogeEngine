#pragma once
#include <unordered_map>
#include <functional>
#include "DogeDefines.h"

DOGE_NAMESPACE_BEGIN

class EventHandler
{
	// eventTarget, function
	std::unordered_map<class Object*, std::vector<std::function<void()>>> clickDownEventListener;
	std::unordered_map<class Object*, std::vector<std::function<void()>>> clickUpEventListener;
	std::unordered_map<class Object*, std::vector<std::function<void()>>> rightClickDownEventListener;
	std::unordered_map<class Object*, std::vector<std::function<void()>>> rightClickUpEventListener;
public:
	void RegisterClickDownEventListener(class Object* eventTarget, std::function<void()> func);
	void DeleteClickDownEventListener(class Object* eventTarget);

	void RegisterClickUpEventListener(class Object* eventTarget, std::function<void()> func);
	void DeleteClickUpEventListener(class Object* eventTarget);

	void RegisterRightClickDownEventListener(class Object* eventTarget, std::function<void()> func);
	void DeleteRightClickDownEventListener(class Object* eventTarget);

	void RegisterRightClickUpEventListener(class Object* eventTarget, std::function<void()> func);
	void DeleteRightClickUpEventListener(class Object* eventTarget);

	void DeleteAllEventListener(class Object* eventTarget);

	void Update();
	void HandleClickEvent(std::unordered_map<class Object*, std::vector<std::function<void()>>>& eventListener);
};

DOGE_NAMESPACE_END