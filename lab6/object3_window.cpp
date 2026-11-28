// object3_window.cpp - реалізація вікна програми Object3
#include "object3_window.h"
#include "determinant.h"
#include "matrix_text.h"

namespace {
const wchar_t WINDOW_TITLE[] =
    L"Object3 - Визначник матриці (Усенко Анастасія, ІМ-51)";
}

Object3Window::Object3Window()
    : hwnd(NULL), hasResult(false), failed(false), size(0)
{
}

bool Object3Window::Register(HINSTANCE hInstance)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = Object3Window::WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIconW(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszClassName = Protocol::OBJ3_CLASS;
    return RegisterClassExW(&wc) != 0;
}

bool Object3Window::Create(HINSTANCE hInstance, int nCmdShow)
{
    HWND h = CreateWindowExW(0, Protocol::OBJ3_CLASS, WINDOW_TITLE,
                             WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                             520, 320, NULL, NULL, hInstance, this);
    if (h == NULL)
        return false;
    ShowWindow(h, nCmdShow);
    UpdateWindow(h);
    return true;
}

LRESULT CALLBACK Object3Window::WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
    Object3Window* self;
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lp;
        self = (Object3Window*)cs->lpCreateParams;
        self->hwnd = hWnd;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)self);
    } else {
        self = (Object3Window*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    }
    if (self == NULL)
        return DefWindowProcW(hWnd, msg, wp, lp);
    return self->HandleMessage(msg, wp, lp);
}

LRESULT Object3Window::HandleMessage(UINT msg, WPARAM wp, LPARAM lp)
{
    // Зареєстроване повідомлення не є константою, тому його перевіряємо окремо
    if (msg == Protocol::MsgObj3Process()) {
        OnProcess((HWND)wp);
        return 0;
    }
    switch (msg) {
    case WM_SIZE:
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        OnPaint();
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Команда від Lab6: прочитати матрицю з буфера обміну, обчислити визначник,
// показати його й надіслати текст результату програмі Lab6
void Object3Window::OnProcess(HWND lab6)
{
    std::wstring text, error;
    Matrix m;
    hasResult = true;
    failed = true;

    if (!ReadClipboard(text)) {
        detText = L"не вдалося прочитати буфер обміну";
    } else if (!ParseMatrix(text, m, error)) {
        detText = error;
    } else {
        size = (int)m.size();
        detText = FormatDeterminant(Determinant(m));
        failed = false;
    }
    InvalidateRect(hwnd, NULL, FALSE);

    std::wstring report = failed
        ? L"Object3: помилка - " + detText
        : L"Object3: визначник матриці " + std::to_wstring(size) + L"\u00D7" +
              std::to_wstring(size) + L" = " + detText;
    SendResult(lab6, report);
}

// Читання тексту з буфера обміну (CF_UNICODETEXT)
bool Object3Window::ReadClipboard(std::wstring& text)
{
    bool opened = false;
    for (int attempt = 0; attempt < 20 && !opened; attempt++) {
        opened = OpenClipboard(hwnd) != FALSE;
        if (!opened)
            Sleep(25);
    }
    if (!opened)
        return false;

    bool ok = false;
    HANDLE h = GetClipboardData(CF_UNICODETEXT);
    if (h != NULL) {
        const wchar_t* src = (const wchar_t*)GlobalLock(h);
        if (src != NULL) {
            text = src;
            GlobalUnlock(h);
            ok = true;
        }
    }
    CloseClipboard();
    return ok;
}

void Object3Window::SendResult(HWND lab6, const std::wstring& text)
{
    if (lab6 == NULL || !IsWindow(lab6))
        return;
    COPYDATASTRUCT cds;
    cds.dwData = Protocol::CMD_RESULT;
    cds.cbData = (DWORD)((text.size() + 1) * sizeof(wchar_t));
    cds.lpData = (PVOID)text.c_str();
    DWORD_PTR res = 0;
    SendMessageTimeoutW(lab6, WM_COPYDATA, (WPARAM)hwnd, (LPARAM)&cds,
                        SMTO_ABORTIFHUNG, 3000, &res);
}

void Object3Window::OnPaint()
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hwnd, &ps);
    RECT rc;
    GetClientRect(hwnd, &rc);
    if (rc.right > 0 && rc.bottom > 0) {
        HDC mem = CreateCompatibleDC(hdc);
        HBITMAP bmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
        HGDIOBJ oldBmp = SelectObject(mem, bmp);
        FillRect(mem, &rc, (HBRUSH)GetStockObject(WHITE_BRUSH));
        SetBkMode(mem, TRANSPARENT);

        HFONT small = CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HFONT big = CreateFontW(-40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HGDIOBJ oldFont = SelectObject(mem, small);

        if (!hasResult) {
            SetTextColor(mem, RGB(110, 110, 110));
            DrawTextW(mem, L"Очікування команди від Lab6\u2026", -1, &rc,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        } else {
            RECT top = { 14, 14, rc.right - 14, 70 };
            SetTextColor(mem, RGB(60, 60, 60));
            std::wstring info = failed
                ? L"Матрицю з буфера обміну опрацювати не вдалося"
                : L"Матрицю " + std::to_wstring(size) + L" \u00D7 " +
                  std::to_wstring(size) + L" прочитано з буфера обміну Windows";
            DrawTextW(mem, info.c_str(), -1, &top, DT_LEFT | DT_WORDBREAK);

            RECT mid = { 14, 70, rc.right - 14, rc.bottom - 14 };
            SetTextColor(mem, failed ? RGB(190, 0, 0) : RGB(0, 70, 160));
            SelectObject(mem, big);
            std::wstring line = failed ? detText : L"det A = " + detText;
            DrawTextW(mem, line.c_str(), -1, &mid,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }

        SelectObject(mem, oldFont);
        DeleteObject(small);
        DeleteObject(big);
        BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, oldBmp);
        DeleteObject(bmp);
        DeleteDC(mem);
    }
    EndPaint(hwnd, &ps);
}
