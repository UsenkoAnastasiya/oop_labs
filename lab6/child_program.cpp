// child_program.cpp - реалізація керування дочірньою програмою
#include "child_program.h"

ChildProgram::ChildProgram(const wchar_t* cls, const wchar_t* exe)
    : windowClass(cls), exeName(exe), hProcess(NULL)
{
}

ChildProgram::~ChildProgram()
{
    if (hProcess != NULL)
        CloseHandle(hProcess);
}

HWND ChildProgram::Locate() const
{
    return FindWindowW(windowClass, NULL);
}

bool ChildProgram::Launch()
{
    // Exe-файли лежать у тій самій папці, що й Lab6.exe (\Debug або \Release)
    wchar_t dir[MAX_PATH];
    DWORD len = GetModuleFileNameW(NULL, dir, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return false;
    while (len > 0 && dir[len - 1] != L'\\')
        len--;
    dir[len] = L'\0';
    std::wstring path = std::wstring(dir) + exeName;

    STARTUPINFOW si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi;
    ZeroMemory(&pi, sizeof(pi));
    if (!CreateProcessW(path.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, dir,
                        &si, &pi))
        return false;

    CloseHandle(pi.hThread);
    if (hProcess != NULL)
        CloseHandle(hProcess);
    hProcess = pi.hProcess;
    return true;
}

// Завершення дочірньої програми при виході з Lab6 (як запущеної нею самою,
// так і такої, що працювала до запуску Lab6)
void ChildProgram::Shutdown()
{
    HWND w = Locate();
    if (w != NULL)
        PostMessageW(w, WM_CLOSE, 0, 0);

    if (hProcess != NULL) {
        if (WaitForSingleObject(hProcess, 2000) == WAIT_TIMEOUT)
            TerminateProcess(hProcess, 0);
        CloseHandle(hProcess);
        hProcess = NULL;
    }
}
