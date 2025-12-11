#include "Window.h"
#include "Core.h"


DOGE_NAMESPACE_BEGIN

Window::Window(HINSTANCE instance_handle, LPCWSTR title, LPCWSTR class_name, SizeF init_size)
{
    window_size = init_size;
    window_class_name = class_name;
    window_title = title;

    MyRegisterClass(instance_handle, class_name);
    InitInstance(instance_handle, title, class_name);
}

ATOM Window::MyRegisterClass(HINSTANCE gameInstance, LPCWSTR className)
{
    WNDCLASSEXW wcex{};

    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;

    // 프로시저 콜백 함수는 __stdcall 호출규약을 준수해야 한다. 클래스의 멤버함수는 this 포인터를 포함해 해당 호출규약을 준수하지 않으므로, static 멤버 함수 또는 전역 함수만 등록할 수 있다.
    // 관리하기 편하게 Core에서 정의한다.
    wcex.lpfnWndProc = Core::WindowProcedure;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = gameInstance;
    wcex.hIcon = LoadIcon(gameInstance, MAKEINTRESOURCE(IDI_DOGEENGINE));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    //wcex.lpszMenuName = MAKEINTRESOURCEW(IDC_CATCHCATS); // 메뉴바는 필요 없음
    wcex.lpszMenuName = NULL;
    wcex.lpszClassName = className;
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}


BOOL Window::InitInstance(HINSTANCE instance_handle, LPCWSTR title, LPCWSTR class_name)
{
    RECT init_rect{ 0, 0, window_size.width, window_size.height };
    AdjustWindowRect(&init_rect, current_style_flags, does_window_have_menu);
    SizeU init_size = init_rect;

    // 창을 생성할 때 등록된 프로시저 함수에 WM_NCCREATE, WM_CREATE 메세지를 Dispatch하여 초기화를 수행하기 때문에, 윈도우 프로시저 함수가 등록되지 않았거나 해당 메세지의 처리가 되어있지 않다면 창이 생성되지 않으므로 주의.
    window_handle = CreateWindowW(class_name, title, current_style_flags, 0, 0, init_size.width, init_size.height, nullptr, nullptr, instance_handle, nullptr);

    if (!window_handle)
    {
        return FALSE;
    }

    ShowWindow(window_handle, SW_SHOWDEFAULT);
    UpdateWindow(window_handle);

    return TRUE;
}


SizeF Window::GetClientSize()
{
    return window_size;
}

SizeF Window::GetWholeWindowSize()
{
    RECT rect{ 0, 0, window_size.width, window_size.height };
    AdjustWindowRect(&rect, current_style_flags, does_window_have_menu);

    return SizeF(rect);
}

std::wstring_view Window::GetWindowTitle()
{
    return window_title;
}

std::wstring_view Window::GetWindowClassName()
{
    return window_class_name;
}

HWND Window::GetWindowHandle()
{
    return window_handle;
}


void Window::SetWindowSize(SizeF new_size)
{
    window_size = new_size;

    // 현재 창 스타일 가져오기
    DWORD exStyle = GetWindowLong(window_handle, GWL_EXSTYLE);

    // GetClientRect는 클라이언트 영역의 크기를 반환하고 AdjustWindowRect는 거기에 비클라이언트 영역의 크기를 더해주는 놈(대입이 아니라 더하는 놈임에 주의)
    RECT new_rect{ 0, 0, (LONG)new_size.width, (LONG)new_size.height };
    AdjustWindowRect(&new_rect, current_style_flags, does_window_have_menu);
    new_size = new_rect;

    SetWindowPos(window_handle, NULL, 0, 0, new_size.width, new_size.height, SWP_NOMOVE | SWP_NOZORDER);
}

void Window::SetWindowStyle(WindowStyle style)
{
    if (is_fullscreen) return;
    if (current_style == style) return;

    // 스타일이 바뀌면 클라이언트 사이즈가 바뀌므로 업데이트 트랙킹을 꺼놓고 스타일 바꾸고 클라이언트 사이즈 재조정한 뒤 트랙킹 켜는 방식으로
    switch (style)
    {
    case WindowStyle::BORDER:
        current_style_flags = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
        current_style = style;

        track_window_size_update = false;
        SetWindowLongPtr(window_handle, GWL_STYLE, current_style_flags);
        SetWindowSize(window_size);
        track_window_size_update = true;

        ShowWindow(window_handle, SW_SHOWDEFAULT);
        break;
    case WindowStyle::BORDERLESS:
        current_style_flags = WS_POPUP;
        current_style = style;

        track_window_size_update = false;
        SetWindowLongPtr(window_handle, GWL_STYLE, current_style_flags);
        SetWindowSize(window_size);
        track_window_size_update = true;

        ShowWindow(window_handle, SW_SHOWDEFAULT);
        break;
    }
}

DOGE_NAMESPACE_END