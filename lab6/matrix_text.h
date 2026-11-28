// matrix_text.h - розбір тексту матриці, прочитаного з буфера обміну
#pragma once
#include "determinant.h"
#include <string>

// Формат: рядки розділені \r\n, числа в рядку - табуляцією (або пропусками).
// Повертає false й текст помилки, якщо дані не є квадратною матрицею цілих.
bool ParseMatrix(const std::wstring& text, Matrix& out, std::wstring& error);
