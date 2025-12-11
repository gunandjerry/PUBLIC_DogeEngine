#include <vector>
#include "SceneManager.h"
#include "Core.h"
#include "TimeManager.h"
#include "Object.h"
#include "PhysicsManager.h"

DOGE_NAMESPACE_BEGIN

void SceneManager::UpdateSceneState()
{
	if (next_scene != nullptr) ApplySceneChange();
}

void SceneManager::ApplySceneChange()
{
	if (next_scene == nullptr) return;

	// Object->BeforeSceneChange() 호출 및 dontDestroyOnSceneChange 오브젝트 옮기기
	std::vector<Object*> object_dont_destroy;
	if (current_scene != nullptr)
	{
		object_dont_destroy = current_scene->GetObjectManager()->GetDontDestroyOnSceneChangeObjects();
		for (Object* obj : object_dont_destroy)
		{
			obj->BeforeSceneChange();
		}

		delete current_scene;
	}

	// 호옥시 obj->InitializeObjectState 이런 데서 current_scene으로 접근할 수도 있으니까 일단 current_scene으로 바꾼 뒤에 호출
	current_scene = next_scene;
	next_scene = nullptr;

	for (Object* obj : object_dont_destroy)
	{
		if (obj->GetInitializeOnSceneChange() == true) obj->InitializeObjectState();
		obj->AfterSceneChange();

		current_scene->GetObjectManager()->AddExistingObject(obj);
	}

	current_scene->InitializeScene();

	// 씬이 로딩되는 동안 누적된 시간이 반영되지 않도록 초기화
	Core::GetInstance().GetTimeManager().InitTime();
	Core::GetInstance().ResetElapsedTimeOfGameLoop();

	//DG::PhysicsManager::GetInstance().ConnectSceneWithPVD(GM.GetCurrentScene()->pxScene);
}

DOGE_NAMESPACE_END