// param_dialog.h - вікно діалогу введення параметрів n, Min, Max
#pragma once
#include "common.h"
#include "protocol.h"

// Модальний діалог. Повертає true, якщо користувач натиснув "Виконати"
// та ввів коректні значення; params - початкові й результуючі значення.
bool ShowParamDialog(HWND owner, HINSTANCE hInst, Protocol::GenerateParams& params);
