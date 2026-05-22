#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
#include <windows.h>

using namespace std;

// =====================================================
// Власне виключення
// =====================================================

class InvalidSymbolException : public exception {

private:

    string message;

public:

    InvalidSymbolException(string msg) {

        message = msg;
    }

    const char* what() const noexcept override {

        return message.c_str();
    }
};

// =====================================================
// Функція перетворення символу в цифру
// =====================================================

int charToDigit(char c, int base) {

    int digit;

    // 0-9
    if (c >= '0' && c <= '9')
        digit = c - '0';

    // A-F
    else if (c >= 'A' && c <= 'F')
        digit = c - 'A' + 10;

    // a-f
    else if (c >= 'a' && c <= 'f')
        digit = c - 'a' + 10;

    else
        throw InvalidSymbolException(
            "Недопустимий символ: " + string(1, c)
        );

    // assert перевірка
    assert(digit >= 0);

    // Перевірка для системи числення
    if (digit >= base)
        throw InvalidSymbolException(
            "Символ '" +
            string(1, c) +
            "' не належить системі числення"
        );

    return digit;
}

// =====================================================
// Перетворення рядка у число
// =====================================================

unsigned long long stringToNumber(
    string str,
    int base) {

    if (base < 2 || base > 16)
        throw invalid_argument(
            "Основа системи повинна бути 2..16"
        );

    unsigned long long result = 0;

    for (int i = 0; i < str.length(); i++) {

        int digit =
            charToDigit(str[i], base);

        result =
            result * base + digit;
    }

    return result;
}

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    try {

        string str;
        int base;

        cout << "Введіть число: ";
        cin >> str;

        cout << "Введіть основу системи: ";
        cin >> base;

        unsigned long long number =
            stringToNumber(str, base);

        cout << "Значення числа = "
            << number
            << endl;
    }

    catch (InvalidSymbolException& e) {

        cout << "Помилка символу: "
            << e.what()
            << endl;
    }

    catch (exception& e) {

        cout << "Помилка: "
            << e.what()
            << endl;
    }

    return 0;
}