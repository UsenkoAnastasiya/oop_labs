// object2_window.cpp - реалізація вікна програми Object2
#include "object2_window.h"

#include <cstring>
#include <random>

namespace {
const wchar_t WINDOW_TITLE[] =
    L"Object2 - Матриця n\u00D7n (Усенко Анастасія, ІМ-51)";
}

Object2Window::Object2Window() : hwnd(NULL), hasData(false), copied(false)
{
    params.n = params.minValue = params.maxValue = 0;
}

bool Object2Window::Register(HINSTANCE hInstance)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = Object2Window::WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIconW(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wc.lpszClassName = Protocol::OBJ2_CLASS;
    return RegisterClassExW(&wc) != 0;
}

bool Object2Window::Create(HINSTANCE hInstance, int nCmdShow)
{
    HWND h = CreateWindowExW(0, Protocol::OBJ2_CLASS, WINDOW_TITLE,
                             WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                             700, 560, NULL, NULL, hInstance, this);
    if (h == NULL)
        return false;
    ShowWindow(h, nCmdShow);
    UpdateWindow(h);
    return true;
}

LRESULT CALLBACK Object2Window::WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
    Object2Window* self;
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lp;
        self = (Object2Window*)cs->lpCreateParams;
        self->hwnd = hWnd;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)self);
    } else {
        self = (Object2Window*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    }
    if (self == NULL)
        return DefWindowProcW(hWnd, msg, wp, lp);
    return self->HandleMessage(msg, wp, lp);
}

LRESULT Object2Window::HandleMessage(UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_COPYDATA:
        return OnCopyData((HWND)wp, (const COPYDATASTRUCT*)lp) ? TRUE : FALSE;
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

// Команда від Lab6: створити матрицю, записати її в буфер обміну й
// повідомити Lab6 про готовність (стан "очікування" -> "дані готові")
bool Object2Window::OnCopyData(HWND sender, const COPYDATASTRUCT* cds)
{
    if (cds == NULL || cds->dwData != Protocol::CMD_GENERATE ||
        cds->cbData != sizeof(Protocol::GenerateParams))
        return false;

    Protocol::GenerateParams p = *(const Protocol::GenerateParams*)cds->lpData;
    if (!Protocol::IsValid(p))
        return false;

    Generate(p);
    copied = CopyToClipboard(MatrixToText());
    InvalidateRect(hwnd, NULL, FALSE);

    // Відповідь надсилається асинхронно, щоб не блокувати Lab6
    PostMessageW(sender, Protocol::MsgObj2Ready(), (WPARAM)hwnd, copied ? 1 : 0);
    return true;
}

void Object2Window::Generate(const Protocol::GenerateParams& p)
{
    params = p;
    std::mt19937 gen((unsigned)GetTickCount() ^
                     ((unsigned)(UINT_PTR)this >> 4));
    std::uniform_int_distribution<int> dist(p.minValue, p.maxValue);
    values.assign((size_t)p.n * p.n, 0);
    for (size_t i = 0; i < values.size(); i++)
        values[i] = dist(gen);
    hasData = true;
}

// Рядки розділено \r\n, числа в рядку - табуляцією
std::wstring Object2Window::MatrixToText() const
{
    std::wstring text;
    for (int r = 0; r < params.n; r++) {
        for (int c = 0; c < params.n; c++) {
            if (c > 0)
                text += L'\t';
            text += std::to_wstring(values[(size_t)r * params.n + c]);
        }
        text += L"\r\n";
    }
    return text;
}

// Запис у буфер обміну Windows у текстовому форматі (CF_UNICODETEXT)
bool Object2Window::CopyToClipboard(const std::wstring& text)
{
    bool opened = false;
    for (int attempt = 0; attempt < 20 && !opened; attempt++) {
        opened = OpenClipboard(hwnd) != FALSE;
        if (!opened)
            Sleep(25);               // буфер тимчасово зайнятий іншою програмою
    }
    if (!opened)
        return false;

    bool ok = false;
    EmptyClipboard();
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t));
    if (mem != NULL) {
        wchar_t* dst = (wchar_t*)GlobalLock(mem);
        if (dst != NULL) {
            memcpy(dst, text.c_str(), (text.size() + 1) * sizeof(wchar_t));
            GlobalUnlock(mem);
            if (SetClipboardData(CF_UNICODETEXT, mem) != NULL)
                ok = true;           // власником пам'яті став буфер обміну
        }
        if (!ok)
            GlobalFree(mem);
    }
    CloseClipboard();
    return ok;
}

void Object2Window::OnPaint()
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
        DrawMatrix(mem, rc);
        BitBlt(hdc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
        SelectObject(mem, oldBmp);
        DeleteObject(bmp);
        DeleteDC(mem);
    }
    EndPaint(hwnd, &ps);
}

// Заголовок і таблиця значень. Розмір шрифту добирається так, щоб уся матриця
// помістилася у вікні.
void Object2Window::DrawMatrix(HDC hdc, const RECT& rc) const
{
    SetBkMode(hdc, TRANSPARENT);
    const int margin = 14;

    HFONT headFont = CreateFontW(-18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(hdc, headFont);

    if (!hasData) {
        RECT r = rc;
        SetTextColor(hdc, RGB(110, 110, 110));
        DrawTextW(hdc, L"Очікування команди від Lab6\u2026", -1, &r,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(hdc, oldFont);
        DeleteObject(headFont);
        return;
    }

    std::wstring head = L"Матриця " + std::to_wstring(params.n) + L" \u00D7 " +
        std::to_wstring(params.n) + L", значення від " +
        std::to_wstring(params.minValue) + L" до " + std::to_wstring(params.maxValue);
    SetTextColor(hdc, RGB(0, 0, 0));
    RECT r1 = { margin, margin, rc.right - margin, margin + 26 };
    DrawTextW(hdc, head.c_str(), -1, &r1, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    HFONT smallFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    SelectObject(hdc, smallFont);
    SetTextColor(hdc, copied ? RGB(0, 120, 0) : RGB(190, 0, 0));
    RECT r2 = { margin, margin + 28, rc.right - margin, margin + 48 };
    DrawTextW(hdc, copied ? L"Дані записано в буфер обміну Windows (текстовий формат)"
                          : L"Не вдалося записати дані в буфер обміну",
              -1, &r2, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);

    // Підбір шрифту таблиці
    const int n = params.n;
    RECT area = { margin, margin + 58, rc.right - margin, rc.bottom - margin };
    int areaW = area.right - area.left, areaH = area.bottom - area.top;
    HFONT cellFont = NULL;
    int cellW = 0, cellH = 0;
    for (int fh = 28; fh >= 8; fh -= 2) {
        HFONT f = CreateFontW(-fh, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
            FIXED_PITCH | FF_MODERN, L"Consolas");
        SelectObject(hdc, f);
        int maxW = 0;
        for (size_t i = 0; i < values.size(); i++) {
            std::wstring s = std::to_wstring(values[i]);
            SIZE sz;
            GetTextExtentPoint32W(hdc, s.c_str(), (int)s.size(), &sz);
            if (sz.cx > maxW) maxW = sz.cx;
        }
        int cw = maxW + 18, ch = fh + 10;
        if (n * cw <= areaW && n * ch <= areaH) {
            cellFont = f; cellW = cw; cellH = ch;
            break;
        }
        if (fh == 8) { cellFont = f; cellW = cw; cellH = ch; break; }
        DeleteObject(f);
    }

    SelectObject(hdc, cellFont);
    SetTextColor(hdc, RGB(0, 0, 0));
    HPEN grid = CreatePen(PS_SOLID, 1, RGB(190, 190, 190));
    HGDIOBJ oldPen = SelectObject(hdc, grid);
    for (int i = 0; i <= n; i++) {
        MoveToEx(hdc, area.left, area.top + i * cellH, NULL);
        LineTo(hdc, area.left + n * cellW, area.top + i * cellH);
        MoveToEx(hdc, area.left + i * cellW, area.top, NULL);
        LineTo(hdc, area.left + i * cellW, area.top + n * cellH);
    }
    for (int rI = 0; rI < n; rI++) {
        for (int c = 0; c < n; c++) {
            std::wstring s = std::to_wstring(values[(size_t)rI * n + c]);
            RECT cell = { area.left + c * cellW, area.top + rI * cellH,
                          area.left + (c + 1) * cellW - 8, area.top + (rI + 1) * cellH };
            DrawTextW(hdc, s.c_str(), -1, &cell,
                      DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        }
    }
    SelectObject(hdc, oldPen);
    DeleteObject(grid);

    SelectObject(hdc, oldFont);
    DeleteObject(cellFont);
    DeleteObject(smallFont);
    DeleteObject(headFont);
}
