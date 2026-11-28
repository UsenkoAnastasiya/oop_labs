// main.cpp - точка входу програми Lab6
#include "common.h"
#include "lab6_window.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    if (!Lab6Window::Register(hInstance))
        return 1;

    Lab6Window window;
    if (!window.Create(hInstance, nCmdShow))
        return 1;

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
