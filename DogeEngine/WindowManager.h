#pragma once
#include <string>
#include "DogeDefines.h"
#include "WinAPIFramework.h"
#include "Size.h"
#include "WindowStyle.h"


DOGE_NAMESPACE_BEGIN

class WindowManager
{
	friend class Core;

	class Window* main_window{ nullptr };
public:
	void CreateMainWindow(HINSTANCE instance_handle, const std::wstring& title, const SizeF& init_size);

	class Window* GetMainWindow();
	SizeF GetMainWindowClientSize();
	SizeF GetWholeSizeOfMainWindow();
	SizeF GetSystemResolution();
	bool IsMainWindowFullscreen();

	void SetMainWindowSize(SizeF new_size);
	void SetMainWindowStyle(WindowStyle style);
	void SetMainWindowPositionCenter();
	void SetCursorVisible(bool visible);
};

// 클라이언트 노출
class WindowUser
{
public:
	static void SetCursorVisible(bool visible);
	static void SetWindowSize(float width, float height);
	static void SetWindowStyle(WindowStyle style);
};

DOGE_NAMESPACE_END

using Window = DogeEngine::WindowUser;