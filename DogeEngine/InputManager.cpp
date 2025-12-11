#include <vector>
#include "InputManager.h"
#include "Core.h"
#include "Size.h"
#include "WindowManager.h"
#include "RenderingManager.h"


DOGE_NAMESPACE_BEGIN

InputManager::InputManager(HWND main_window_handle) : main_window_handle(main_window_handle)
{
}

void InputManager::UpdateKeyState()
{
	// Keyboard & Mouse -> WM_MSG
	std::vector<char> change_to_press_next_frame; // 현재 down인 경우, 별도의 조작이 없다면 다음 프레임엔 press로 변경
	std::vector<char> change_to_none_next_frame; // 현재 up인 경우, 별도의 조작이 없다면 다음 프레임엔 none으로 변경
	while (!KeyEventQueue.empty())
	{
		std::pair<char, KeyState> event = KeyEventQueue.front();
		KeyEventQueue.pop_front();

		if (event.second == KeyState::KeyDown)
		{
			switch (keyState[event.first])
			{
			case KeyState::None:
				keyState[event.first] = KeyState::KeyDown;
				change_to_press_next_frame.push_back(event.first);
				break;
			case KeyState::KeyUp:
				keyState[event.first] = KeyState::KeyDown;
				change_to_press_next_frame.push_back(event.first);
				break;
			case KeyState::KeyDown:
				break;
			case KeyState::KeyPress:
				break;
			}
		}
		else if (event.second == KeyState::KeyUp)
		{
			switch (keyState[event.first])
			{
			case KeyState::None:
				break;
			case KeyState::KeyUp:
				break;
			case KeyState::KeyDown:
				keyState[event.first] = KeyState::KeyUp;
				change_to_none_next_frame.push_back(event.first);
				break;
			case KeyState::KeyPress:
				keyState[event.first] = KeyState::KeyUp;
				change_to_none_next_frame.push_back(event.first);
				break;
			}
		}
		// 다음 두 분기는 윈도우 메시지가 아니라 KeyManager가 이전에 Enter였던 키에 대해 임의로 집어넣은 특별한 경우임
		else if (event.second == KeyState::KeyPress)
		{
			switch (keyState[event.first])
			{
			case KeyState::None:
				break;
			case KeyState::KeyUp:
				break;
			case KeyState::KeyDown:
				keyState[event.first] = KeyState::KeyPress;
				break;
			case KeyState::KeyPress:
				break;
			}
		}
		else if (event.second == KeyState::None)
		{
			switch (keyState[event.first])
			{
			case KeyState::None:
				break;
			case KeyState::KeyUp:
				keyState[event.first] = KeyState::None;
				break;
			case KeyState::KeyDown:
				break;
			case KeyState::KeyPress:
				break;
			}
		}
	}

	for (char key : change_to_press_next_frame)
	{
		KeyEventQueue.push_back(std::pair<char, KeyState>(key, KeyState::KeyPress));
	}
	for (char key : change_to_none_next_frame)
	{
		KeyEventQueue.push_back(std::pair<char, KeyState>(key, KeyState::None));
	}


	// GamePad (DirectXTK GamePad)
	//auto state = GamePadManager->GetState(0);

}
void InputManager::ResetScrollingAmount()
{
	scrolling_amount = 0;
}
void InputManager::ResetKeyStateOnLoseFocus()
{
	for (int i = 0; i < LAST_KEY_CODE; ++i)
	{
		if (keyState[i] == KeyState::KeyDown || keyState[i] == KeyState::KeyPress)
		{
			keyState[i] = KeyState::None;
		}
	}
}
KeyState InputManager::GetKeyState(int keyCode)
{
	return keyState[keyCode];
}
KeyState InputManager::GetKeyState(KeyCode keyCode)
{
	return GetKeyState(static_cast<int>(keyCode));
}
int InputManager::GetScrollAmount()
{
	return Core::GetInstance().GetInputManager().scrolling_amount;
}

void InputManager::SetScrollAmount(int amount)
{
	Core::GetInstance().GetInputManager().scrolling_amount = amount;
}


bool InputManager::IsDown(KeyCode key)
{
	return Core::GetInstance().GetInputManager().keyState[static_cast<int>(key)] == KeyState::KeyDown;
}
bool InputManager::IsUp(KeyCode key)
{
	return Core::GetInstance().GetInputManager().keyState[static_cast<int>(key)] == KeyState::KeyUp;
}
bool InputManager::IsPress(KeyCode key)
{
	return Core::GetInstance().GetInputManager().keyState[static_cast<int>(key)] == KeyState::KeyPress;
}





Vector2 InputManager::GetMousePosition()
{
	InputManager& im = Core::GetInstance().GetInputManager();

	POINT mouse_pos;
	GetCursorPos(&mouse_pos);
	ScreenToClient(im.main_window_handle, &mouse_pos);

	Vector2 pos{ (float)mouse_pos.x, (float)mouse_pos.y };

	if (Core::GetInstance().GetRenderingManager().GetFullscreenState())
	{
		// 풀스크린인 경우, 시스템의 해상도와 텍스쳐 사이즈를 고려함.
		WindowManager& wm = Core::GetInstance().GetWindowManager();
		SizeF window_size = wm.GetMainWindowClientSize();
		SizeF system_resolution = wm.GetSystemResolution();
		pos.x = pos.x * (window_size.width / system_resolution.width);
		pos.y = pos.y * (window_size.height / system_resolution.height);
	}

	return pos;
}
Vector2 InputManager::GetMousePositionRatio()
{
	InputManager& im = Core::GetInstance().GetInputManager();

	POINT mouse_pos;
	GetCursorPos(&mouse_pos);
	ScreenToClient(im.main_window_handle, &mouse_pos);

	WindowManager& wm = Core::GetInstance().GetWindowManager();
	SizeF window_size = wm.GetMainWindowClientSize();
	Vector2 ratio{ mouse_pos.x / window_size.width, mouse_pos.y / window_size.height };

	if (Core::GetInstance().GetRenderingManager().GetFullscreenState())
	{
		// 풀스크린인 경우, 시스템의 해상도와 텍스쳐 사이즈를 고려함.
		SizeF system_resolution = wm.GetSystemResolution();
		ratio.x = ratio.x * (window_size.width / system_resolution.width);
		ratio.y = ratio.y * (window_size.height / system_resolution.height);
	}

	return ratio;
}

Vector2 InputManager::GetSystemMousePosition()
{
	POINT mouse_pos;
	GetCursorPos(&mouse_pos);

	return Vector2{ (float)mouse_pos.x, (float)mouse_pos.y };
}

DOGE_NAMESPACE_END