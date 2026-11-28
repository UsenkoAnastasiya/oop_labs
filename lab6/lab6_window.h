// lab6_window.h - головне вікно програми Lab6 (менеджер):
// керує програмами Object2 та Object3 за допомогою автомата станів
#pragma once
#include "common.h"
#include "protocol.h"
#include "child_program.h"
#include <string>

class Lab6Window {
public:
    Lab6Window();

    static bool Register(HINSTANCE hInst);
    bool Create(HINSTANCE hInst, int nCmdShow);

private:
    Lab6Window(const Lab6Window&);
    Lab6Window& operator=(const Lab6Window&);

    // Стани автомата: Lab6 сама, без участі користувача, переходить
    // зі стану в стан за повідомленнями та таймером
    enum State {
        ST_IDLE,               // очікування команди користувача
        ST_WAIT_OBJ2_WINDOW,   // Object2 запускається, чекаємо на її вікно
        ST_WAIT_OBJ2_DATA,     // команду надіслано, чекаємо, поки матриця буде в буфері
        ST_WAIT_OBJ3_WINDOW,   // Object3 запускається, чекаємо на її вікно
        ST_WAIT_OBJ3_RESULT    // Object3 обчислює визначник
    };

    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);

    HMENU BuildMenu();
    bool OnCreate();
    void OnSize();
    void OnCommand(int id);
    void OnTimer();
    LRESULT OnCopyData(const COPYDATASTRUCT* cds);
    void OnDestroy();

    // Переходи автомата
    void OnRun();                         // пункт меню "Виконати"
    void StartObject2();
    void OnObject2Window(HWND obj2);
    void OnObject2Ready(bool success);
    void StartObject3();
    void OnObject3Window(HWND obj3);
    void Finish(const std::wstring& result);
    void Fail(const std::wstring& message);
    void SetState(State s);

    void ArrangeWindows();                // розташувати вікна, щоб було видно результати
    void Log(const std::wstring& text);

    HWND hwnd;
    HINSTANCE hInst;
    HWND hStatus;
    HWND hLog;
    State state;
    int ticks;                            // лічильник очікування (по 100 мс)
    Protocol::GenerateParams params;
    ChildProgram obj2;
    ChildProgram obj3;
};
