#pragma once
#include <deque>
#include <memory>
#include "DogeDefines.h"
#include "Vector2.h"
#include "WinAPIFramework.h"
//#include <GamePad.h>


// To do
// 1. 게임 패드 - DirectInput 또는 XInput과 병용?
// 2. 창에서 포커스가 나가고 돌아올 때 PRESSED 상태로 기록해놨던 키의 처리 -> PRESSED 상태에서 나간 경우 유지하기/뗀 상태로 바꾸기 토글 가능하도록, 이와 별개로 포커스가 나갔다가 다시 돌아왔을 때는 그 시점의 키 상태로 갱신하는 것이 바람직함.
// 3. 비트맵의 크기와 사용하는 클라이언트 좌표계가 다를 경우의 처리 -> 원본 비트맵 크기의 배율로만 관리하는 것이 심플함.

// Memo
// 1. 매 프레임 루프 최상단에서 키 상태 갱신 후 유지, 동기적인 방식 사용 -> 프레임 내 상태 동기화를 위해 필수.
// 2. DirectInput은 내부적으로 윈도우 메세지를 처리하여 동작함. 마우스, 키보드의 경우 불필요한 오버헤드를 늘릴 뿐이니 패드 용으로만 사용할 것.
// 3. GetAsyncKeyState는 창의 포커싱 여부와 무관하게 윈도우의 입력 상태를 가져오므로 비용도 크고, 다른 앱에 의해 후킹될 가능성도 있음. MSDN은 WM_KEYUP, WM_KEYDOWN을 쓸 것을 권고함.
// 4. 마우스 좌표를 사용하는 방법은 두 가지가 있다. (1) 창 사이즈의 비율로 파악하기, (2) 창의 좌표로 파악하기.
//	전자의 경우 비트맵의 크기와 상관없이 현재 창의 사이즈, 현재 커서의 좌표의 비율을 전달하면 된다.
//	하지만 후자의 경우엔 main window의 크기와 rendering manager의 텍스쳐 사이즈 상의 괴리가 발생할 경우
//	이에 대한 추가적인 조치가 필요하다.



DOGE_NAMESPACE_BEGIN

enum class KeyState { None, KeyUp, KeyDown, KeyPress };
enum class KeyCode
{
	MouseLeft = 0x01,
	MouseRight = 0x02,
	MouseCancle = 0x03,
	MouseMiddle = 0x04,
	Backspace = 0x08,
	Tab = 0x09,
	Clear = 0x0C,
	Enter = 0x0D,
	Shift = 0x10,
	Ctrl = 0x11,
	Alt = 0x12,
	Pause = 0x13,
	CapsLock = 0x14,
	Esc = 0x1B,
	Space = 0x20,
	PageUp = 0x21,
	PageDown = 0x22,
	End = 0x23,
	Home = 0x24,
	ArrowLeft = 0x25,
	ArrowUp = 0x26,
	ArrowRight = 0x27,
	ArrowDown = 0x28,
	Print = 0x2A,
	Insert = 0x2D,
	Delete = 0x2E,
	Num0 = 0x30,
	Num1,
	Num2,
	Num3,
	Num4,
	Num5,
	Num6,
	Num7,
	Num8,
	Num9,
	A = 0x41,
	B,
	C,
	D,
	E,
	F,
	G,
	H,
	I,
	J,
	K,
	L,
	M,
	N,
	O,
	P,
	Q,
	R,
	S,
	T,
	U,
	V,
	W,
	X,
	Y,
	Z,
	WindowLeft = 0x5B,
	WindowRight = 0x5C,
	Numpad0 = 0x60,
	Numpad1,
	Numpad2,
	Numpad3,
	Numpad4,
	Numpad5,
	Numpad6,
	Numpad7,
	Numpad8,
	Numpad9,
	F1 = 0x70,
	F2,
	F3,
	F4,
	F5,
	F6,
	F7,
	F8,
	F9,
	F10,
	F11,
	F12,
	NumLock = 0x90,
	ScrollLock = 0x91,
	ShiftLeft = 0xA0,
	ShiftRight = 0xA1,
	CtrlLeft = 0xA2,
	CtrlRight = 0xA3,
	AltLeft = 0xA4,
	AltRight = 0xA5,
};

class InputManager
{
	friend class Core;

	static constexpr uint LAST_KEY_CODE = 255;

	KeyState keyState[LAST_KEY_CODE + 1]{};
	std::deque<std::pair<char, KeyState>> KeyEventQueue;
	int scrolling_amount{ 0 };

	HWND main_window_handle;

public:
	InputManager(HWND main_window_handle);
	InputManager(const InputManager&) = delete;
	InputManager(InputManager&&) = delete;

	KeyState GetKeyState(int keyCode);
	KeyState GetKeyState(KeyCode keyCode);

	static int GetScrollAmount();
	static void SetScrollAmount(int amount);

	static bool IsDown(KeyCode);
	static bool IsUp(KeyCode);
	static bool IsPress(KeyCode);

	// 클라이언트 좌표 기준 마우스 좌표 반환
	static Vector2 GetMousePosition();
	// 클라이언트 좌표 기준 마우스 좌표 비율 반환
	static Vector2 GetMousePositionRatio();

	// 현재 시스템 해상도 기준 마우스 좌표 반환
	static Vector2 GetSystemMousePosition();

private:
	void UpdateKeyState();
	void ResetScrollingAmount();

	void ResetKeyStateOnLoseFocus();
};

DOGE_NAMESPACE_END

using Input = DogeEngine::InputManager;
using KeyState = DogeEngine::KeyState;
using KeyCode = DogeEngine::KeyCode;