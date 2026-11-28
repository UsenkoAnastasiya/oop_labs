// determinant.h - обчислення визначника квадратної матриці
#pragma once
#include <string>
#include <vector>

typedef std::vector<std::vector<long double> > Matrix;

// Метод Гаусса з вибором головного елемента. Порожня матриця - 1.
long double Determinant(Matrix a);

// Текст результату: ціле число, якщо |det| < 1e15, інакше експоненційний запис
std::wstring FormatDeterminant(long double det);
