// object3_window.h - головне вікно програми Object3 (варіант 1):
// читає матрицю з буфера обміну Windows і показує її визначник
#pragma once
#include "common.h"
#include "protocol.h"
#include <string>

class Object3Window {
public:
    Object3Window();

    static bool Register(HINSTANCE hInst);
    bool Create(HINSTANCE hInst, int nCmdShow);

private:
    Object3Window(const Object3Window&);
    Object3Window& operator=(const Object3Window&);

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);

    void OnProcess(HWND lab6);       // команда від Lab6: обчислити визначник
    bool ReadClipboard(std::wstring& text);
    void SendResult(HWND lab6, const std::wstring& text);
    void OnPaint();

    HWND hwnd;
    bool hasResult;
    bool failed;
    int size;                        // розмір матриці
    std::wstring detText;            // визначник або текст помилки
};
