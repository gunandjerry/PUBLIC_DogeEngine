#pragma once
#include "DogeDefines.h"
#include "WinAPIFramework.h"
#include "DirectXFramework.h"
#include "ImGUIFramework.h"
#include "EngineSettings.h"

#include "Size.h"


// Memo
// 1. 게임 루프의 관리, 윈도우 메세지의 처리, 서비스 로케이터로서의 역할, 여러 매니저 간의 참조 중재

// Todo
// 1. 현재 매니저 초기화 작업 중 렌더링 매니저가 리소스 매니저를 필요로 하고(스카이박스 기본 텍스쳐와 메쉬 등), 리소스 매니저가 렌더링 매니저를 필요로하는(텍스쳐 생성을 위해 디바이스 필요) 상황이 있다.
//	대충 함수로 빼놨는데, 이걸 좀 괜찮은 방식으로 바꿀 수 없을까? 기본적으로 모든 매니저들이 DI를 사용했으면 좋겠다. 다만 이러면 클라이언트가 의존성을 주입하는 건 불가능해서, 따로 클라이언트용 static 함수들을 만들던가 해야 한다.

DOGE_NAMESPACE_BEGIN

class Core
{
	EngineSettings settings;
	HINSTANCE instance_handle;
	bool shutdown{ false };
	bool is_initialized{ false };

	float elapsed_time_after_fixed_update{ 0.0f };
	float elapsed_time_after_drawing{ 0.0f }; // 이것보단 VSync의 사용을 권장


private:
	Core() = default;
public:
	Core(Core&& core) = delete;
	Core(const Core& core) = delete;
	~Core();

	static Core& GetInstance();
	static Core& CreateCore(HINSTANCE instance_handle, class EngineInitializationDescription& description);

	static LRESULT CALLBACK WindowProcedure(HWND window_handle, UINT message, WPARAM wParam, LPARAM lParam);


private:
	class TimeManager* time_manager{ nullptr };
	class InputManager* input_manager{ nullptr };
	class SceneManager* scene_manager{ nullptr };
	class SoundManager* sound_manager{ nullptr };
	class DebugManager* debug_manager{ nullptr };
	class WindowManager* window_manager{ nullptr };
	class NetworkManager* network_manager{ nullptr };
	class PhysicsManager* physics_manager{ nullptr };
	class ResourceManager* resource_manager{ nullptr };
	class RenderingManager* rendering_manager{ nullptr };
	class DogeEditor* doge_editor{ nullptr };
public:
	class TimeManager& GetTimeManager();
	class InputManager& GetInputManager();
	class SceneManager& GetSceneManager();
	class SoundManager& GetSoundManager();
	class DebugManager& GetDebugManager();
	class WindowManager& GetWindowManager();
	class NetworkManager& GetNetworkManager();
	class PhysicsManager& GetPhysicsManager();
	class ResourceManager& GetResourceManager();
	class RenderingManager& GetRenderingManager();
	class DogeEditor& GetDogeEditor();



	// Game loop
public:
	void RunGame();
	void RunEditor();
private:
	void RunGameLoop(); // 메인 게임 루프
	void RunEditorLoop(); // 에디터 루프


	
	// Event
private:
	void OnLoseFocus(); // 창의 포커스를 잃었을 때 (WM_KILLFOCUS)
	void OnRecoverFocus(); // 창의 포커스를 얻었을 때 (WM_SETFOCUS)
	void OnEnterSizeMove(); // 창의 제목표시줄을 잡고 이동시키거나 테두리를 잡고 크기를 바꾸기 시작했을 때 (WM_ENTERSIZEMOVE)
	void OnExitSizeMove(); // 창의 이동, 크기 변경 동작을 멈췄을 때 (WM_EXITSIZEMOVE)




	// Control
public:
	void ResetElapsedTimeOfGameLoop();
	void Pause();
	void Resume();
	void ShutDownGame();



	// ETC
public:
	float GetFixedUpdateInterval();
};

DOGE_NAMESPACE_END