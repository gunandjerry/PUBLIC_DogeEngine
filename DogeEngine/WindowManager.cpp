#include "WindowManager.h"
#include "Window.h"
#include "Core.h"
#include "RenderingManager.h"

DOGE_NAMESPACE_BEGIN

void WindowManager::CreateMainWindow(HINSTANCE instance_handle, const std::wstring& title, const SizeF& size)
{
	main_window = new Window(instance_handle, title.c_str(), L"MainWindow", size);
}

Window* WindowManager::GetMainWindow()
{
	return main_window;
}

SizeF WindowManager::GetMainWindowClientSize()
{
	return main_window->GetClientSize();
}

SizeF WindowManager::GetWholeSizeOfMainWindow()
{
	return main_window->GetWholeWindowSize();
}

SizeF WindowManager::GetSystemResolution()
{
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	return SizeF{ (float)screenWidth, (float)screenHeight };
}

bool WindowManager::IsMainWindowFullscreen()
{
	return main_window->GetFullscreenState();
}

void WindowManager::SetMainWindowSize(SizeF new_size)
{
	main_window->SetWindowSize(new_size);
}

void WindowManager::SetMainWindowStyle(WindowStyle style)
{
	main_window->SetWindowStyle(style);
}

void WindowManager::SetMainWindowPositionCenter()
{
	int screenWidth = GetSystemMetrics(SM_CXSCREEN);
	int screenHeight = GetSystemMetrics(SM_CYSCREEN);

	// 스타일 있으면 ClientSize랑 윈도우 사이즈랑 달라진다
	SizeF client_size = main_window->GetClientSize();
	SizeF window_size = main_window->GetWholeWindowSize();
	
	SetWindowPos(main_window->GetWindowHandle(), NULL, screenWidth * 0.5f - window_size.width * 0.5f, screenHeight * 0.5f - window_size.height * 0.5f, window_size.width, window_size.height, 0);
}

void WindowManager::SetCursorVisible(bool visible)
{
	ShowCursor(visible);
}




void WindowUser::SetCursorVisible(bool visible)
{
	Core::GetInstance().GetWindowManager().SetCursorVisible(visible);
}

void WindowUser::SetWindowSize(float width, float height)
{
	Core::GetInstance().GetWindowManager().SetMainWindowSize({ width, height });
}

void WindowUser::SetWindowStyle(WindowStyle style)
{
	Core::GetInstance().GetWindowManager().SetMainWindowStyle(style);
}

DOGE_NAMESPACE_END