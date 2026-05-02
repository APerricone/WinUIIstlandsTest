#include <Windows.h>
const wchar_t* className = L"PERRY_WIN32_WINUI";

// follow the steps in:
// https://learn.microsoft.com/en-us/windows/uwp/xaml-islands/host-standard-control-with-xaml-islands-cpp

static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{

    WNDCLASS wc;
    // Register the main window class. 
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = (WNDPROC)WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszMenuName = nullptr;
    wc.lpszClassName = className;

    if(!RegisterClass(&wc))
        return false;

    HWND hWnd = CreateWindowEx(
        0,                      // dwExStyle
        className,              // lpClassName
        L"WinUI test",          // lpWindowName
        WS_OVERLAPPEDWINDOW,    // dwStyle
        CW_USEDEFAULT,          // x
        CW_USEDEFAULT,          // y
        CW_USEDEFAULT,          // nWidth
        CW_USEDEFAULT,          // nHeight
        nullptr,             // hWndParent
        (HMENU)nullptr,            // hMenu
        hInstance,              // hInstance
        NULL                    // lpParam
    );
    UpdateWindow(hWnd);
    ShowWindow(hWnd, SW_SHOW);
    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
    return 0;
}
