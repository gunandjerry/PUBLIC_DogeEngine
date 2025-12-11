#pragma once
#include <string>
#include "WinAPIFramework.h"
#include "DogeDefines.h"
#include "Size.h"
#include "WindowStyle.h"

DOGE_NAMESPACE_BEGIN

class Window
{
	std::wstring window_title;
	std::wstring window_class_name;

	HWND window_handle;
	SizeF window_size;
	bool track_window_size_update{ true };
	bool is_fullscreen{ false };

	const long long default_style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;

	WindowStyle current_style = WindowStyle::BORDERLESS;
	long long current_style_flags = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
	long long current_ex_style = WS_EX_APPWINDOW; // 작업표시줄에 창을 표시한다. 창 사이즈에 영향은 없다.
	bool does_window_have_menu{ false }; // 윈도우 메뉴바(상단 타이틀 바 아래에 있는 메뉴표시줄) 유무. 게임에선 쓸 일 없다.

	//long long window_style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;
	//bool is_window_has_title_menu{ true };

	// 둥근 모서리같이 윈도우의 세부적인 모양같은 건 대부분 Desktop Window Manager를 통해 이루어지며 이건 창이 생성된 후에 적용되기 때문에 속성값으로 변경이 불가능하다.


	ATOM MyRegisterClass(HINSTANCE instance_handle, LPCWSTR class_name);
	BOOL InitInstance(HINSTANCE instance_handle, LPCWSTR title, LPCWSTR class_name);
public:
	Window(HINSTANCE instance_handle, LPCWSTR title, LPCWSTR class_name, SizeF init_size);
	
	SizeF GetClientSize(); // 클라이언트 영역의 크기
	SizeF GetWholeWindowSize(); // 스타일을 포함한 전체 창 영역의 크기
	std::wstring_view GetWindowTitle();
	std::wstring_view GetWindowClassName();
	HWND GetWindowHandle();

	void SetWindowSize(SizeF new_size);
	void SetWindowStyle(WindowStyle style);
	void SetFullscreenState(bool state) { is_fullscreen = state; }

	bool GetTrackWindowSizeUpdate() { return track_window_size_update; }
	bool GetFullscreenState() { return is_fullscreen; }
};

DOGE_NAMESPACE_END