// determinant.cpp - реалізація обчислення визначника
#include "determinant.h"

#include <cmath>
#include <sstream>
#include <utility>

long double Determinant(Matrix a)
{
    const size_t n = a.size();
    long double det = 1.0L;

    for (size_t col = 0; col < n; col++) {
        // Вибір головного елемента в стовпчику
        size_t pivot = col;
        for (size_t r = col + 1; r < n; r++) {
            if (std::fabs((double)a[r][col]) > std::fabs((double)a[pivot][col]))
                pivot = r;
        }
        if (a[pivot][col] == 0.0L)
            return 0.0L;                 // вироджена матриця
        if (pivot != col) {
            std::swap(a[pivot], a[col]);
            det = -det;                  // перестановка рядків міняє знак
        }
        det *= a[col][col];
        for (size_t r = col + 1; r < n; r++) {
            long double k = a[r][col] / a[col][col];
            for (size_t c = col; c < n; c++)
                a[r][c] -= k * a[col][c];
        }
    }
    return det;
}

std::wstring FormatDeterminant(long double det)
{
    if (std::fabs((double)det) < 1e15) {
        long long v = (long long)(det < 0 ? det - 0.5L : det + 0.5L);
        return std::to_wstring(v);
    }
    std::wostringstream out;
    out.precision(6);
    out << std::scientific << (double)det;
    return out.str();
}
