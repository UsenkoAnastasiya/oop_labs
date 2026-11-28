// protocol.h - протокол обміну повідомленнями між програмами Lab6, Object2, Object3.
//
// Lab6 -> Object2 : WM_COPYDATA (dwData = CMD_GENERATE, дані = GenerateParams)
// Object2 -> Lab6 : зареєстроване повідомлення MsgObj2Ready (PostMessage)
// Lab6 -> Object3 : зареєстроване повідомлення MsgObj3Process (PostMessage)
// Object3 -> Lab6 : WM_COPYDATA (dwData = CMD_RESULT, дані = текст результату)
// Матриця передається від Object2 до Object3 через буфер обміну Windows (текст).
// Завершення: Lab6 надсилає Object2 та Object3 стандартне повідомлення WM_CLOSE.
#pragma once
#include "common.h"

namespace Protocol {

const wchar_t LAB6_CLASS[] = L"Lab6ManagerWindow";
const wchar_t OBJ2_CLASS[] = L"Lab6Object2Window";
const wchar_t OBJ3_CLASS[] = L"Lab6Object3Window";
const wchar_t OBJ2_EXE[]   = L"Object2.exe";
const wchar_t OBJ3_EXE[]   = L"Object3.exe";

const ULONG_PTR CMD_GENERATE = 1;   // Lab6 -> Object2: створити матрицю
const ULONG_PTR CMD_RESULT   = 2;   // Object3 -> Lab6: текст результату

const int MAX_N = 12;                // найбільший розмір матриці
const int MAX_ABS_VALUE = 1000000;   // межі значень Min, Max

// Параметри варіанта 1: n, Min, Max
struct GenerateParams {
    int n;
    int minValue;
    int maxValue;
};

inline bool IsValid(const GenerateParams& p)
{
    return p.n >= 1 && p.n <= MAX_N &&
           p.minValue <= p.maxValue &&
           p.minValue >= -MAX_ABS_VALUE && p.maxValue <= MAX_ABS_VALUE;
}

// Повідомлення, зареєстровані через RegisterWindowMessage: однакові номери
// у всіх процесах, які реєструють одне й те саме ім'я.
// wParam = HWND відправника, lParam = 1 (успіх) або 0 (помилка).
inline UINT MsgObj2Ready()
{
    static const UINT m = RegisterWindowMessageW(L"Lab6.Object2.Ready");
    return m;
}

// wParam = HWND програми Lab6, якій потрібно надіслати результат
inline UINT MsgObj3Process()
{
    static const UINT m = RegisterWindowMessageW(L"Lab6.Object3.Process");
    return m;
}

}  // namespace Protocol
