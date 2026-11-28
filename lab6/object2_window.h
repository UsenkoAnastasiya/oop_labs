// object2_window.h - головне вікно програми Object2 (варіант 1):
// створює матрицю n x n цілих чисел, показує її та записує в буфер обміну
#pragma once
#include "common.h"
#include "protocol.h"
#include <string>
#include <vector>

class Object2Window {
public:
    Object2Window();

    static bool Register(HINSTANCE hInst);
    bool Create(HINSTANCE hInst, int nCmdShow);

private:
    Object2Window(const Object2Window&);
    Object2Window& operator=(const Object2Window&);

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);

    bool OnCopyData(HWND sender, const COPYDATASTRUCT* cds);
    void OnPaint();

    void Generate(const Protocol::GenerateParams& params);
    std::wstring MatrixToText() const;          // текст для буфера обміну
    bool CopyToClipboard(const std::wstring& text);
    void DrawMatrix(HDC hdc, const RECT& area) const;

    HWND hwnd;
    bool hasData;
    bool copied;                  // дані записано в буфер обміну
    Protocol::GenerateParams params;
    std::vector<int> values;      // матриця n x n по рядках
};
