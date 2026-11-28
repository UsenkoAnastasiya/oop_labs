// lab6_window.cpp - реалізація головного вікна Lab6
#include "lab6_window.h"
#include "ids.h"
#include "param_dialog.h"

namespace {

const wchar_t WINDOW_TITLE[] =
    L"Lab6 - Менеджер програм Object2 та Object3 (Усенко Анастасія, ІМ-51)";
const UINT_PTR TIMER_ID = 1;
const UINT TIMER_MS = 100;
const int TIMEOUT_TICKS = 100;           // 10 секунд на кожен етап
const int STATUS_HEIGHT = 28;

void PlaceWindow(HWND w, int x, int y, int cx, int cy)
{
    if (w == NULL || !IsWindow(w))
        return;
    if (IsIconic(w) || IsZoomed(w))
        ShowWindow(w, SW_RESTORE);
    SetWindowPos(w, HWND_TOP, x, y, cx, cy, SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

}  // namespace

Lab6Window::Lab6Window()
    : hwnd(NULL), hInst(NULL), hStatus(NULL), hLog(NULL), state(ST_IDLE), ticks(0),
      obj2(Protocol::OBJ2_CLASS, Protocol::OBJ2_EXE),
      obj3(Protocol::OBJ3_CLASS, Protocol::OBJ3_EXE)
{
    params.n = 5;                        // початкові значення діалогу
    params.minValue = -10;
    params.maxValue = 10;
}

bool Lab6Window::Register(HINSTANCE hInstance)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = Lab6Window::WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wc.hIconSm = LoadIconW(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = Protocol::LAB6_CLASS;
    return RegisterClassExW(&wc) != 0;
}

HMENU Lab6Window::BuildMenu()
{
    HMENU bar = CreateMenu();

    HMENU task = CreatePopupMenu();
    AppendMenuW(task, MF_STRING, IDM_RUN, L"&Виконати завдання\u2026");
    AppendMenuW(task, MF_SEPARATOR, 0, NULL);
    AppendMenuW(task, MF_STRING, IDM_EXIT, L"Ви&хід");

    HMENU help = CreatePopupMenu();
    AppendMenuW(help, MF_STRING, IDM_ABOUT, L"&Про програму");

    AppendMenuW(bar, MF_POPUP, (UINT_PTR)task, L"&Завдання");
    AppendMenuW(bar, MF_POPUP, (UINT_PTR)help, L"&Довідка");
    return bar;
}

bool Lab6Window::Create(HINSTANCE hInstance, int nCmdShow)
{
    hInst = hInstance;
    HMENU menu = BuildMenu();
    HWND h = CreateWindowExW(0, Protocol::LAB6_CLASS, WINDOW_TITLE,
                             WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                             CW_USEDEFAULT, CW_USEDEFAULT, 700, 420,
                             NULL, menu, hInstance, this);
    if (h == NULL) {
        DestroyMenu(menu);
        return false;
    }
    ShowWindow(h, nCmdShow);
    UpdateWindow(h);
    return true;
}

LRESULT CALLBACK Lab6Window::WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
    Lab6Window* self;
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW* cs = (CREATESTRUCTW*)lp;
        self = (Lab6Window*)cs->lpCreateParams;
        self->hwnd = hWnd;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, (LONG_PTR)self);
    } else {
        self = (Lab6Window*)GetWindowLongPtrW(hWnd, GWLP_USERDATA);
    }
    if (self == NULL)
        return DefWindowProcW(hWnd, msg, wp, lp);
    return self->HandleMessage(msg, wp, lp);
}

LRESULT Lab6Window::HandleMessage(UINT msg, WPARAM wp, LPARAM lp)
{
    // Зареєстроване повідомлення від Object2: матриця створена й лежить у буфері
    if (msg == Protocol::MsgObj2Ready()) {
        OnObject2Ready(lp != 0);
        return 0;
    }
    switch (msg) {
    case WM_CREATE:
        return OnCreate() ? 0 : -1;
    case WM_SIZE:
        OnSize();
        return 0;
    case WM_COMMAND:
        OnCommand(LOWORD(wp));
        return 0;
    case WM_TIMER:
        if (wp == TIMER_ID)
            OnTimer();
        return 0;
    case WM_COPYDATA:
        return OnCopyData((const COPYDATASTRUCT*)lp);
    case WM_DESTROY:
        OnDestroy();
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

bool Lab6Window::OnCreate()
{
    HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    hStatus = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE,
                              0, 0, 0, 0, hwnd, (HMENU)(UINT_PTR)IDC_STATUS, hInst, NULL);
    hLog = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                           WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOINTEGRALHEIGHT |
                           LBS_NOSEL, 0, 0, 0, 0, hwnd, (HMENU)(UINT_PTR)IDC_LOG,
                           hInst, NULL);
    if (hStatus == NULL || hLog == NULL)
        return false;
    SendMessageW(hStatus, WM_SETFONT, (WPARAM)font, TRUE);
    SendMessageW(hLog, WM_SETFONT, (WPARAM)font, TRUE);
    SetState(ST_IDLE);
    Log(L"Lab6 запущено. Оберіть Завдання \u2192 Виконати завдання\u2026");
    return true;
}

void Lab6Window::OnSize()
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    MoveWindow(hStatus, 8, 0, rc.right - 16, STATUS_HEIGHT, TRUE);
    MoveWindow(hLog, 0, STATUS_HEIGHT, rc.right, rc.bottom - STATUS_HEIGHT, TRUE);
}

void Lab6Window::OnCommand(int id)
{
    switch (id) {
    case IDM_RUN:
        OnRun();
        break;
    case IDM_EXIT:
        DestroyWindow(hwnd);
        break;
    case IDM_ABOUT:
        MessageBoxW(hwnd,
            L"Lab6 - менеджер програм Object2 та Object3\n"
            L"Виконала: Усенко Анастасія, група ІМ-51\n\n"
            L"Номер у списку 25, варіант 25 mod 4 = 1:\n"
            L"Object2 створює матрицю n\u00D7n та записує її в буфер обміну,\n"
            L"Object3 читає матрицю й показує її визначник.",
            L"Про програму", MB_OK | MB_ICONINFORMATION);
        break;
    }
}

// ----------------------------------------------------------- Автомат станів ---

void Lab6Window::SetState(State s)
{
    state = s;
    ticks = 0;
    const wchar_t* text = L"";
    switch (s) {
    case ST_IDLE:             text = L"Стан: очікування команди користувача"; break;
    case ST_WAIT_OBJ2_WINDOW: text = L"Стан: запуск Object2\u2026"; break;
    case ST_WAIT_OBJ2_DATA:   text = L"Стан: Object2 створює матрицю\u2026"; break;
    case ST_WAIT_OBJ3_WINDOW: text = L"Стан: запуск Object3\u2026"; break;
    case ST_WAIT_OBJ3_RESULT: text = L"Стан: Object3 обчислює визначник\u2026"; break;
    }
    SetWindowTextW(hStatus, text);
    if (s == ST_IDLE)
        KillTimer(hwnd, TIMER_ID);
    else
        SetTimer(hwnd, TIMER_ID, TIMER_MS, NULL);
}

// Пункт меню: діалог параметрів, далі все відбувається автоматично
void Lab6Window::OnRun()
{
    if (state != ST_IDLE) {
        MessageBoxW(hwnd, L"Попереднє завдання ще виконується.", L"Lab6",
                    MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (!ShowParamDialog(hwnd, hInst, params))
        return;

    SendMessageW(hLog, LB_RESETCONTENT, 0, 0);
    Log(L"Параметри: n = " + std::to_wstring(params.n) + L", Min = " +
        std::to_wstring(params.minValue) + L", Max = " + std::to_wstring(params.maxValue));
    StartObject2();
}

void Lab6Window::StartObject2()
{
    HWND w = obj2.Locate();
    if (w != NULL) {
        Log(L"Object2 уже запущено, використовую наявний екземпляр");
        OnObject2Window(w);
        return;
    }
    Log(L"Запуск Object2.exe\u2026");
    if (!obj2.Launch()) {
        Fail(L"не вдалося запустити Object2.exe (файл має бути в одній папці з Lab6.exe)");
        return;
    }
    SetState(ST_WAIT_OBJ2_WINDOW);
}

void Lab6Window::OnObject2Window(HWND w)
{
    ArrangeWindows();
    Log(L"Надсилаю Object2 команду створити матрицю (WM_COPYDATA)");

    COPYDATASTRUCT cds;
    cds.dwData = Protocol::CMD_GENERATE;
    cds.cbData = sizeof(params);
    cds.lpData = &params;
    DWORD_PTR res = 0;
    if (SendMessageTimeoutW(w, WM_COPYDATA, (WPARAM)hwnd, (LPARAM)&cds,
                            SMTO_ABORTIFHUNG, 5000, &res) == 0 || res == 0) {
        Fail(L"Object2 не прийняла команду");
        return;
    }
    SetState(ST_WAIT_OBJ2_DATA);
}

void Lab6Window::OnObject2Ready(bool success)
{
    if (state != ST_WAIT_OBJ2_DATA)
        return;                          // повідомлення не за станом ігнорується
    if (!success) {
        Fail(L"Object2 не змогла записати матрицю в буфер обміну");
        return;
    }
    Log(L"Object2: матрицю створено, показано й записано в буфер обміну");
    StartObject3();
}

void Lab6Window::StartObject3()
{
    HWND w = obj3.Locate();
    if (w != NULL) {
        Log(L"Object3 уже запущено, використовую наявний екземпляр");
        OnObject3Window(w);
        return;
    }
    Log(L"Запуск Object3.exe\u2026");
    if (!obj3.Launch()) {
        Fail(L"не вдалося запустити Object3.exe (файл має бути в одній папці з Lab6.exe)");
        return;
    }
    SetState(ST_WAIT_OBJ3_WINDOW);
}

void Lab6Window::OnObject3Window(HWND w)
{
    ArrangeWindows();
    Log(L"Надсилаю Object3 команду обчислити визначник");
    PostMessageW(w, Protocol::MsgObj3Process(), (WPARAM)hwnd, 0);
    SetState(ST_WAIT_OBJ3_RESULT);
}

// Результат від Object3 (WM_COPYDATA з текстом)
LRESULT Lab6Window::OnCopyData(const COPYDATASTRUCT* cds)
{
    if (cds == NULL || cds->dwData != Protocol::CMD_RESULT || cds->cbData < sizeof(wchar_t) ||
        state != ST_WAIT_OBJ3_RESULT)
        return FALSE;
    const wchar_t* text = (const wchar_t*)cds->lpData;
    size_t len = cds->cbData / sizeof(wchar_t);
    std::wstring result(text, wcsnlen(text, len));
    Finish(result);
    return TRUE;
}

void Lab6Window::Finish(const std::wstring& result)
{
    Log(result);
    ArrangeWindows();
    Log(L"Завдання виконано. Можна запустити його повторно.");
    SetState(ST_IDLE);
}

void Lab6Window::Fail(const std::wstring& message)
{
    Log(L"ПОМИЛКА: " + message);
    SetState(ST_IDLE);
}

// Опитування таймером: поява вікон запущених програм і контроль часу очікування
void Lab6Window::OnTimer()
{
    ticks++;
    if (state == ST_WAIT_OBJ2_WINDOW) {
        HWND w = obj2.Locate();
        if (w != NULL) {
            OnObject2Window(w);
            return;
        }
    } else if (state == ST_WAIT_OBJ3_WINDOW) {
        HWND w = obj3.Locate();
        if (w != NULL) {
            OnObject3Window(w);
            return;
        }
    }
    if (ticks > TIMEOUT_TICKS)
        Fail(L"перевищено час очікування відповіді від програми");
}

// ----------------------------------------------------------------- Службові ---

// Розташування вікон: ліворуч зверху Lab6, під нею Object3 (визначник),
// праворуч на всю висоту Object2 (матриця)
void Lab6Window::ArrangeWindows()
{
    RECT wa;
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    int W = wa.right - wa.left, H = wa.bottom - wa.top;
    int leftW = W * 2 / 5;

    PlaceWindow(hwnd, wa.left, wa.top, leftW, H / 2);
    PlaceWindow(obj3.Locate(), wa.left, wa.top + H / 2, leftW, H - H / 2);
    PlaceWindow(obj2.Locate(), wa.left + leftW, wa.top, W - leftW, H);
}

void Lab6Window::Log(const std::wstring& text)
{
    SYSTEMTIME t;
    GetLocalTime(&t);
    wchar_t stamp[16];
    wsprintfW(stamp, L"[%02d:%02d:%02d] ", t.wHour, t.wMinute, t.wSecond);
    std::wstring line = stamp + text;
    int idx = (int)SendMessageW(hLog, LB_ADDSTRING, 0, (LPARAM)line.c_str());
    SendMessageW(hLog, LB_SETTOPINDEX, idx, 0);
}

// При виході Lab6 автоматично завершує Object2 та Object3
void Lab6Window::OnDestroy()
{
    KillTimer(hwnd, TIMER_ID);
    obj2.Shutdown();
    obj3.Shutdown();
    PostQuitMessage(0);
}
