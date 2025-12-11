#include "Core.h"
#include "EngineInitializationDescription.h"
#include "Color.h"

#include "TimeManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "DebugManager.h"
#include "WindowManager.h"
#include "NetworkManager.h"
#include "PhysicsManager.h"
#include "ResourceManager.h"
#include "RenderingManager.h"
#include "RenderingStateManager.h"
#include "ShaderResourceManager.h"

#include "Window.h"
#include "Object.h"
#include "Camera.h"

#include "DogeEditor.h"

// CreateCore에서 ImGUI 초기화할 때 이 함수 서명이 필요해서 맨 위에 둬야 한다.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

DOGE_NAMESPACE_BEGIN


// Memo
// 1. ImGui는 디버깅용이기 때문에 해상도가 변할 때 크기가 같이 변하면 안 됨 + ImGui는 그려질 영역의 사이즈를 텍스쳐 크기가 변해도 고정한다.
//	근데 문제는 풀스크린 모드로 전환할 경우 텍스쳐 크기는 고정한 채로 이걸 시스템 해상도 크기로 늘려서 그리게 되기 때문에 이 때는 ImGUI 창들도 어쩔 수 없이 늘어난다는 것. -> 근데 클라이언트 좌표계가 그 늘어난 크기를 따라가진 않기 때문에 괴리가 발생한다.
//	따라서 전체화면일 때는 ImGUI로 LPARAM을 전달하기 전에 보정을 거쳐야 한다. -> 이게 최선일까?
// 2. WindowManager에서 SetMainWindowSize 호출 후에 RenderingManager::OnWindowSizeUpdate() 호출해볼까 했는데 그렇게 되면 초기화 문제가 있음.
LRESULT Core::WindowProcedure(HWND window_handle, UINT message, WPARAM wParam, LPARAM lParam)
{
	Core& core = Core::GetInstance();

	if (message == WM_MOUSEMOVE)
	{
		if (core.GetWindowManager().IsMainWindowFullscreen())
		{
			WindowManager& wm = Core::GetInstance().GetWindowManager();
			SizeF window_size = wm.GetMainWindowClientSize();
			SizeF system_resolution = wm.GetSystemResolution();

			POINTS pt = MAKEPOINTS(lParam);
			pt.x = pt.x * (window_size.width / system_resolution.width);
			pt.y = pt.y * (window_size.height / system_resolution.height);
			lParam = MAKELPARAM(pt.x, pt.y);

			if (ImGui_ImplWin32_WndProcHandler(window_handle, message, wParam, lParam)) return 0;
		}
	}
	else
	{
		if (ImGui_ImplWin32_WndProcHandler(window_handle, message, wParam, lParam)) return 0;
	}


	// WM_MOVE 창의 제목표시줄을 잡고 이동할 때
	// WM_SIZE 창의 사이즈를 변경할 때
	switch (message)
	{
	case WM_SETFOCUS:
	{
		// FOCUS류 메시지 이용하지 않고 GetFocus()로 현재 포커스가 있는 창의 핸들 가져와서 비교해도 된다고 함.
		if (core.is_initialized) core.OnRecoverFocus();
	}
	break;
	case WM_KILLFOCUS:
	{
		if (core.is_initialized) core.OnLoseFocus();
	}
	break;
	case WM_ENTERSIZEMOVE:
	{
		if (core.is_initialized) core.OnEnterSizeMove();
	}
	break;
	case WM_EXITSIZEMOVE:
	{
		if (core.is_initialized) core.OnExitSizeMove();
	}
	break;
	case WM_MOVE:
	{
		// WM_MOVE 메세지에 의해 루프가 멈추면 창을 움직이는 동안 렌더링이 일어나지 않게 되므로, 수동으로 루프를 호출한다.
		if (core.is_initialized) core.RunGameLoop();
	}
	break;
	case WM_SIZE:
	{
		if (core.is_initialized)
		{
			// 풀스크린 전환 토글에 의한 사이즈 변경은 무시한다.
			static bool is_fullscreen_before{ false };
			bool is_fullscreen = core.rendering_manager->GetFullscreenState();
			if (is_fullscreen_before != is_fullscreen)
			{
				is_fullscreen_before = is_fullscreen;
				if (is_fullscreen == true)
				{
					core.window_manager->GetMainWindow()->SetWindowStyle(WindowStyle::BORDERLESS);
				}
				core.window_manager->GetMainWindow()->SetFullscreenState(is_fullscreen);
				break;
			}

			bool track_window_size_update = core.window_manager->GetMainWindow()->GetTrackWindowSizeUpdate();
			if (track_window_size_update == false) break;

			int width = LOWORD(lParam);   // 클라이언트 영역 너비
			int height = HIWORD(lParam);  // 클라이언트 영역 높이
			Debug::LogEvent(std::format("Main window client size changed. ({} x {})", width, height));

			SizeF new_size{ (float)width, (float)height };
				
			core.rendering_manager->OnWindowSizeUpdate(new_size, is_fullscreen);
			is_fullscreen_before = is_fullscreen;
		}
	}
	break;
	case WM_LBUTTONDOWN:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(1, KeyState::KeyDown));
	}
	break;
	case WM_RBUTTONDOWN:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(2, KeyState::KeyDown));
	}
	break;
	case WM_MBUTTONDOWN:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(4, KeyState::KeyDown));
	}
	break;
	case WM_KEYDOWN:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(wParam, KeyState::KeyDown));
	}
	break;
	case WM_LBUTTONUP:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(1, KeyState::KeyUp));
	}
	break;
	case WM_RBUTTONUP:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(2, KeyState::KeyUp));
	}
	break;
	case WM_MBUTTONUP:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(4, KeyState::KeyUp));
	}
	break;
	case WM_KEYUP:
	{
		if (core.is_initialized) core.input_manager->KeyEventQueue.push_back(std::pair<char, KeyState>(wParam, KeyState::KeyUp));
	}
	break;
	case WM_MOUSEWHEEL:
	{
		if (core.is_initialized) core.input_manager->scrolling_amount = GET_WHEEL_DELTA_WPARAM(wParam);
	}
	break;
	// 굳이 이걸로 안 하고 필요할 때 GetCursorPos 함수를 쓰는 게 낫다.
	/*case WM_MOUSEMOVE:
	{
	}
	break;*/
	case WM_PAINT:
	{
		// 기본적으로 WinAPI는 창이 가려졌다가 다시 보이는 등 '다시 그려야 될 필요가 있을 때, 그 부분에 한해서' 다시 그린다.
		// 그러나 게임의 경우 매 프레임 전체 화면이 갱신되어야 하므로, ValidateRect나 BeginPaint - EndPaint를 사용해 화면 전체를 다시 그리는 영역으로 설정할 필요가 있다.
		ValidateRect(window_handle, NULL);
		if (core.is_initialized) core.RunGameLoop();
		break;
	}
	case WM_DESTROY:
	{
		PostQuitMessage(0);
		break;
	}
	case WM_COMMAND:
	{
		int wmId = LOWORD(wParam);
		switch (wmId)
		{
		case IDM_EXIT:
			DestroyWindow(window_handle);
			break;
		default:
			return DefWindowProc(window_handle, message, wParam, lParam);
		}
	}
	// CreateWindow 함수를 호출할 때, WM_NCCREATE, WM_CREATE 메세지에 의해 창 초기화 동작이 수행되므로, 다음 코드가 있어야 창이 생성된다.
	default:
		return DefWindowProc(window_handle, message, wParam, lParam);
	}

	return 0;
}


Core::~Core()
{
	delete time_manager;
	delete input_manager;
	delete sound_manager;
	delete network_manager;

	delete scene_manager;
	delete physics_manager;

	delete rendering_manager;
	delete resource_manager;
	delete window_manager;
	delete debug_manager;
}

Core& Core::GetInstance()
{
	static Core instance;
	return instance;
}

Core& Core::CreateCore(HINSTANCE instance_handle, EngineInitializationDescription& description)
{
	Core& core = GetInstance();

	core.instance_handle = instance_handle;
	core.settings.debug_mode = description.debug_mode;

	core.window_manager = new WindowManager();
	core.window_manager->CreateMainWindow(instance_handle, description.window_title, SizeF{ description.width, description.height });
	core.debug_manager = new DebugManager(true, false);
	core.rendering_manager = new RenderingManager(SizeF{ description.width, description.height }, core.window_manager->GetMainWindow()->GetWindowHandle());
	core.physics_manager = new PhysicsManager();
	core.resource_manager = new ResourceManager();
	core.resource_manager->CreateBuiltInResource();
	core.rendering_manager->InitializeSkybox();
	core.scene_manager = new SceneManager();
	core.network_manager = new NetworkManager();
	core.sound_manager = new SoundManager();
	core.input_manager = new InputManager(core.window_manager->GetMainWindow()->GetWindowHandle());
	core.time_manager = new TimeManager();

	core.is_initialized = true;

	return core;
}




TimeManager& Core::GetTimeManager()
{
	return *time_manager;
}
InputManager& Core::GetInputManager()
{
	return *input_manager;
}
SceneManager& Core::GetSceneManager()
{
	return *scene_manager;
}
SoundManager& Core::GetSoundManager()
{
	return *sound_manager;
}
DebugManager& Core::GetDebugManager()
{
	return *debug_manager;
}
WindowManager& Core::GetWindowManager()
{
	return *window_manager;
}
NetworkManager& Core::GetNetworkManager()
{
	return *network_manager;
}
PhysicsManager& Core::GetPhysicsManager()
{
	return *physics_manager;
}
ResourceManager& Core::GetResourceManager()
{
	return *resource_manager;
}
RenderingManager& Core::GetRenderingManager()
{
	return *rendering_manager;
}

DogeEditor& Core::GetDogeEditor()
{
	return *doge_editor;
}






void Core::RunGame()
{
	MSG msg;
	while (!shutdown)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;
			TranslateMessage(&msg); // 키보드 메시지 해석을 위해 필요
			DispatchMessage(&msg); // 윈도우 프로시저에 메세지 전달 / 윈도우 프로시저는 윈API 핵심 동작만 수행, 다른 엔진 동작들은 모두 HandleWindowMessage에서 처리 / 프로시저 함수는 OS에 의해 비동기적으로 호출되는 걸로 보임
		}
		else
		{
			if (settings.pause == true) continue;
			RunGameLoop();
		}
	}
}

void Core::RunEditor()
{
	doge_editor = new DogeEditor();


	MSG msg;
	while (!shutdown)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT) break;
			TranslateMessage(&msg); // 키보드 메시지 해석을 위해 필요
			DispatchMessage(&msg); // 윈도우 프로시저에 메세지 전달 / 윈도우 프로시저는 윈API 핵심 동작만 수행, 다른 엔진 동작들은 모두 HandleWindowMessage에서 처리 / 프로시저 함수는 OS에 의해 비동기적으로 호출되는 걸로 보임
		}
		else
		{
			RunEditorLoop();
		}
	}
}

void Core::RunGameLoop()
{
	time_manager->UpdateTime();

	if (settings.on_focus)
	{
		input_manager->UpdateKeyState();
	}

	if (Scene* current_scene = scene_manager->GetCurrentScene(); current_scene != nullptr)
	{
		elapsed_time_after_fixed_update += time_manager->GetActualDeltaTime();
		while (elapsed_time_after_fixed_update >= settings.fixed_update_interval)
		{
			elapsed_time_after_fixed_update -= settings.fixed_update_interval;
			current_scene->FixedUpdate();
			current_scene->PhysicsUpdate(settings.fixed_update_interval);
		}

		sound_manager->UpdateFMODSystem();
		current_scene->Update();

		current_scene->LateUpdate();

		current_scene->WriteDeathNote();

		current_scene->GetObjectManager()->UpdateWorldTransform();
		rendering_manager->DrawScene(current_scene->mainCamera, current_scene->GetObjectManager()->GetEnableObjectsVector());
		rendering_manager->FlipDC(time_manager->GetActualDeltaTime());
	}
	
	time_manager->Debug_AddUpdateCount();

	input_manager->ResetScrollingAmount();

	scene_manager->UpdateSceneState();
}

void Core::RunEditorLoop()
{
	time_manager->UpdateTime();

	if (settings.on_focus)
	{
		input_manager->UpdateKeyState();
	}

	if (Scene* current_scene = scene_manager->GetCurrentScene(); current_scene != nullptr)
	{
		elapsed_time_after_fixed_update += time_manager->GetActualDeltaTime();
		while (elapsed_time_after_fixed_update >= settings.fixed_update_interval)
		{
			elapsed_time_after_fixed_update -= settings.fixed_update_interval;
			current_scene->FixedUpdate();
		}

		sound_manager->UpdateFMODSystem();
		current_scene->Update();

		current_scene->LateUpdate();

		current_scene->GetObjectManager()->UpdateWorldTransform();
		rendering_manager->DrawScene(current_scene->mainCamera, current_scene->GetObjectManager()->GetEnableObjectsVector());
		rendering_manager->FlipDC(time_manager->GetActualDeltaTime());
	}

	time_manager->Debug_AddUpdateCount();

	input_manager->ResetScrollingAmount();

	scene_manager->UpdateSceneState();
}



void Core::OnLoseFocus()
{
	if (Scene* scene = scene_manager->GetCurrentScene(); scene != nullptr)
	{
		scene->OnLoseFocus();
	}

	input_manager->ResetKeyStateOnLoseFocus();

	settings.on_focus = false;
	if (settings.pause_on_focus_out == true) settings.pause = true;
}
void Core::OnRecoverFocus()
{
	if (Scene* scene = scene_manager->GetCurrentScene(); scene != nullptr)
	{
		scene->OnRecoverFocus();
	}

	settings.on_focus = true;
	if (settings.resume_on_focus_recover == true) settings.pause = false;
}
void Core::OnEnterSizeMove()
{
	if (Scene* scene = scene_manager->GetCurrentScene(); scene != nullptr)
	{
		scene->OnEnterSizeMove();
	}
}
void Core::OnExitSizeMove()
{
	if (Scene* scene = scene_manager->GetCurrentScene(); scene != nullptr)
	{
		scene->OnExitSizeMove();
	}
}

void Core::ResetElapsedTimeOfGameLoop()
{
	elapsed_time_after_fixed_update = 0.0f;
	elapsed_time_after_drawing = 0.0f;
}

void Core::Pause()
{
	settings.pause = true;
}
void Core::Resume()
{
	settings.pause = false;
	time_manager->InitTime();
}
void Core::ShutDownGame()
{
	shutdown = true;
}

float Core::GetFixedUpdateInterval()
{
	return settings.fixed_update_interval;
}


DOGE_NAMESPACE_END