#pragma once
#include <type_traits>
#include "Scene.h"
#include "Core.h"
#include "DogeDefines.h"


DOGE_NAMESPACE_BEGIN

class SceneManager
{
	Scene* current_scene { nullptr };
	// 현재 프레임의 마지막에 next_scene을 current_scene으로 교체한다.
	Scene* next_scene{ nullptr };

public:
	template <typename T> requires std::is_base_of_v<Scene, T>
	static void LoadScene(T* pre_loaded_scene = nullptr);

	void UpdateSceneState();
private:
	void ApplySceneChange(); // nextScene을 currentScene으로 갈아끼움


public:
	Scene* GetCurrentScene() { return current_scene; }
};

template<typename T> requires std::is_base_of_v<Scene, T>
inline void SceneManager::LoadScene(T* pre_loaded_scene)
{
	SceneManager& sm = Core::GetInstance().GetSceneManager();

	Scene* scene = pre_loaded_scene;
	if (scene == nullptr)
	{
		scene = new T;
	}

	sm.next_scene = scene;

	// 최초 로드시
	if (sm.current_scene == nullptr) sm.ApplySceneChange();
}



DOGE_NAMESPACE_END

using SceneManager = DogeEngine::SceneManager;