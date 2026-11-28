// param_dialog.cpp - реалізація діалогу параметрів (шаблон у пам'яті)
#include "param_dialog.h"

#include <cwchar>

namespace {

const int IDC_N   = 101;
const int IDC_MIN = 102;
const int IDC_MAX = 103;

struct DialogData {
    Protocol::GenerateParams* params;
    HINSTANCE hInst;
};

HWND AddControl(HWND dlg, HINSTANCE hInst, const wchar_t* cls, const wchar_t* text,
                DWORD style, DWORD exStyle, int x, int y, int w, int h, int id)
{
    HWND c = CreateWindowExW(exStyle, cls, text, WS_CHILD | WS_VISIBLE | style,
                             x, y, w, h, dlg, (HMENU)(UINT_PTR)id, hInst, NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
    return c;
}

bool ReadInt(HWND dlg, int id, int& value)
{
    wchar_t buf[32];
    GetDlgItemTextW(dlg, id, buf, 32);
    wchar_t* end = NULL;
    long v = wcstol(buf, &end, 10);
    if (end == buf || *end != L'\0')
        return false;
    value = (int)v;
    return true;
}

void SetInt(HWND dlg, int id, int value)
{
    wchar_t buf[32];
    wsprintfW(buf, L"%d", value);
    SetDlgItemTextW(dlg, id, buf);
}

void OnInit(HWND dlg, DialogData* data)
{
    const int clientW = 330, clientH = 190;
    SetWindowLongPtrW(dlg, DWLP_USER, (LONG_PTR)data);
    HINSTANCE hi = data->hInst;

    wchar_t label[80];
    wsprintfW(label, L"Розмір матриці n (1\u2026%d):", Protocol::MAX_N);
    AddControl(dlg, hi, L"STATIC", label, SS_LEFT, 0, 20, 24, 170, 20, -1);
    AddControl(dlg, hi, L"STATIC", L"Min (мінімальне значення):", SS_LEFT, 0, 20, 62, 170, 20, -1);
    AddControl(dlg, hi, L"STATIC", L"Max (максимальне значення):", SS_LEFT, 0, 20, 100, 170, 20, -1);
    AddControl(dlg, hi, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 205, 20, 100, 24, IDC_N);
    AddControl(dlg, hi, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 205, 58, 100, 24, IDC_MIN);
    AddControl(dlg, hi, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 205, 96, 100, 24, IDC_MAX);
    AddControl(dlg, hi, L"BUTTON", L"Виконати", WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 60, 142, 110, 30, IDOK);
    AddControl(dlg, hi, L"BUTTON", L"Скасувати", WS_TABSTOP | BS_PUSHBUTTON, 0, 185, 142, 110, 30, IDCANCEL);

    SetInt(dlg, IDC_N, data->params->n);
    SetInt(dlg, IDC_MIN, data->params->minValue);
    SetInt(dlg, IDC_MAX, data->params->maxValue);

    // Розмір і розташування по центру вікна-власника
    RECT wr = { 0, 0, clientW, clientH };
    AdjustWindowRect(&wr, (DWORD)GetWindowLongPtrW(dlg, GWL_STYLE), FALSE);
    int w = wr.right - wr.left, h = wr.bottom - wr.top;
    RECT ow;
    HWND owner = GetWindow(dlg, GW_OWNER);
    if (owner == NULL || !GetWindowRect(owner, &ow))
        GetWindowRect(GetDesktopWindow(), &ow);
    SetWindowPos(dlg, NULL, ow.left + ((ow.right - ow.left) - w) / 2,
                 ow.top + ((ow.bottom - ow.top) - h) / 2, w, h, SWP_NOZORDER);

    SetFocus(GetDlgItem(dlg, IDC_N));
    SendDlgItemMessageW(dlg, IDC_N, EM_SETSEL, 0, -1);
}

bool OnOk(HWND dlg, DialogData* data)
{
    Protocol::GenerateParams p;
    if (!ReadInt(dlg, IDC_N, p.n) || !ReadInt(dlg, IDC_MIN, p.minValue) ||
        !ReadInt(dlg, IDC_MAX, p.maxValue)) {
        MessageBoxW(dlg, L"Введіть цілі числа в усі поля.", L"Помилка введення",
                    MB_OK | MB_ICONWARNING);
        return false;
    }
    if (!Protocol::IsValid(p)) {
        wchar_t text[256];
        wsprintfW(text,
                  L"Допустимі значення: 1 \u2264 n \u2264 %d, Min \u2264 Max, "
                  L"значення Min та Max від -%d до %d.",
                  Protocol::MAX_N, Protocol::MAX_ABS_VALUE, Protocol::MAX_ABS_VALUE);
        MessageBoxW(dlg, text, L"Помилка введення", MB_OK | MB_ICONWARNING);
        return false;
    }
    *data->params = p;
    return true;
}

INT_PTR CALLBACK DlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        OnInit(dlg, (DialogData*)lp);
        return FALSE;                       // фокус встановлено вручну
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK) {
            DialogData* data = (DialogData*)GetWindowLongPtrW(dlg, DWLP_USER);
            if (OnOk(dlg, data))
                EndDialog(dlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            EndDialog(dlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

}  // namespace

bool ShowParamDialog(HWND owner, HINSTANCE hInst, Protocol::GenerateParams& params)
{
    alignas(DWORD) BYTE buffer[256];
    ZeroMemory(buffer, sizeof(buffer));
    DLGTEMPLATE* dt = (DLGTEMPLATE*)buffer;
    dt->style = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME;
    dt->cx = 200;
    dt->cy = 120;
    WORD* p = (WORD*)(dt + 1);
    *p++ = 0;                               // без меню
    *p++ = 0;                               // стандартний клас діалогу
    wcscpy((wchar_t*)p, L"Параметри завдання: матриця n\u00D7n");

    DialogData data = { &params, hInst };
    INT_PTR r = DialogBoxIndirectParamW(hInst, dt, owner, DlgProc, (LPARAM)&data);
    return r == IDOK;
}
