// child_program.h - керування дочірньою програмою (Object2 або Object3):
// пошук її вікна, запуск з папки Lab6 і завершення
#pragma once
#include "common.h"
#include <string>

class ChildProgram {
public:
    ChildProgram(const wchar_t* windowClass, const wchar_t* exeName);
    ~ChildProgram();

    HWND Locate() const;          // вікно програми, якщо вона вже запущена, інакше NULL
    bool Launch();                // запустити exe-файл з тієї ж папки, що й Lab6
    void Shutdown();              // надіслати WM_CLOSE та дочекатися завершення

private:
    ChildProgram(const ChildProgram&);
    ChildProgram& operator=(const ChildProgram&);

    const wchar_t* windowClass;
    const wchar_t* exeName;
    HANDLE hProcess;              // процес, запущений самою Lab6 (інакше NULL)
};
