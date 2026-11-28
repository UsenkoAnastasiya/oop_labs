// matrix_text.cpp - розбір тексту матриці
#include "matrix_text.h"

#include <cwchar>
#include <cwctype>

bool ParseMatrix(const std::wstring& text, Matrix& out, std::wstring& error)
{
    out.clear();
    size_t pos = 0;
    while (pos <= text.size()) {
        size_t end = text.find(L'\n', pos);
        if (end == std::wstring::npos)
            end = text.size();
        std::wstring line = text.substr(pos, end - pos);
        pos = end + 1;

        std::vector<long double> row;
        const wchar_t* p = line.c_str();
        while (true) {
            while (*p != L'\0' && (iswspace(*p) != 0))
                p++;
            if (*p == L'\0')
                break;
            wchar_t* stop = NULL;
            long v = wcstol(p, &stop, 10);
            if (stop == p || (*stop != L'\0' && iswspace(*stop) == 0)) {
                error = L"у буфері обміну є нечислові дані";
                return false;
            }
            row.push_back((long double)v);
            p = stop;
        }
        if (!row.empty())
            out.push_back(row);
    }

    if (out.empty()) {
        error = L"у буфері обміну немає матриці";
        return false;
    }
    for (size_t i = 0; i < out.size(); i++) {
        if (out[i].size() != out.size()) {
            error = L"матриця в буфері обміну не квадратна";
            return false;
        }
    }
    return true;
}
