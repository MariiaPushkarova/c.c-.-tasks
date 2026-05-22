#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <windows.h>

using namespace std;

// =====================================================
// Клас Interval
// =====================================================

template <typename T>

class Interval {

private:

    pair<T, T> borders;

    bool leftIncluded;
    bool rightIncluded;

    bool leftInfinity;
    bool rightInfinity;

public:

    // Конструктор
    Interval(
        T left,
        T right,
        bool lInc = true,
        bool rInc = true,
        bool lInf = false,
        bool rInf = false
    ) {

        borders.first = left;
        borders.second = right;

        leftIncluded = lInc;
        rightIncluded = rInc;

        leftInfinity = lInf;
        rightInfinity = rInf;
    }

    // Виведення
    void print() {

        if (leftIncluded)
            cout << "[";
        else
            cout << "(";

        if (leftInfinity)
            cout << "-inf";
        else
            cout << borders.first;

        cout << ", ";

        if (rightInfinity)
            cout << "+inf";
        else
            cout << borders.second;

        if (rightIncluded)
            cout << "]";
        else
            cout << ")";

        cout << endl;
    }

    // =================================================
    // Перевірка перетину
    // =================================================

    bool intersects(
        const Interval<T>& other) const {

        T left1 = borders.first;
        T right1 = borders.second;

        T left2 = other.borders.first;
        T right2 = other.borders.second;

        // Нескінченності
        if (rightInfinity ||
            other.leftInfinity)
            return true;

        if (other.rightInfinity ||
            leftInfinity)
            return true;

        return !(right1 < left2 ||
            right2 < left1);
    }

    // =================================================
    // Перетин
    // =================================================

    Interval<T> intersection(
        const Interval<T>& other) const {

        if (!intersects(other))
            throw runtime_error(
                "Інтервали не перетинаються!"
            );

        T newLeft;
        T newRight;

        bool newLInf = false;
        bool newRInf = false;

        // Ліва межа
        if (leftInfinity)
            newLeft = other.borders.first;

        else if (other.leftInfinity)
            newLeft = borders.first;

        else
            newLeft =
            max(
                borders.first,
                other.borders.first
            );

        // Права межа
        if (rightInfinity)
            newRight = other.borders.second;

        else if (other.rightInfinity)
            newRight = borders.second;

        else
            newRight =
            min(
                borders.second,
                other.borders.second
            );

        return Interval<T>(
            newLeft,
            newRight
        );
    }

    // =================================================
    // Об'єднання
    // =================================================

    Interval<T> unite(
        const Interval<T>& other) const {

        if (!intersects(other))
            throw runtime_error(
                "Інтервали не можна об'єднати!"
            );

        T newLeft;
        T newRight;

        bool newLInf = false;
        bool newRInf = false;

        // Ліва межа
        if (leftInfinity ||
            other.leftInfinity) {

            newLInf = true;
            newLeft = T();
        }
        else {

            newLeft =
                min(
                    borders.first,
                    other.borders.first
                );
        }

        // Права межа
        if (rightInfinity ||
            other.rightInfinity) {

            newRInf = true;
            newRight = T();
        }
        else {

            newRight =
                max(
                    borders.second,
                    other.borders.second
                );
        }

        return Interval<T>(
            newLeft,
            newRight,
            true,
            true,
            newLInf,
            newRInf
        );
    }
};

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n;

    cout << "Кількість інтервалів: ";
    cin >> n;

    vector< Interval<int> > arr;

    for (int i = 0; i < n; i++) {

        int l, r;

        cout << "\nІнтервал "
            << i + 1
            << endl;

        cout << "Ліва межа: ";
        cin >> l;

        cout << "Права межа: ";
        cin >> r;

        arr.push_back(
            Interval<int>(l, r)
        );
    }

    cout << "\nВсі інтервали:\n";

    for (int i = 0; i < n; i++) {

        arr[i].print();
    }

    // =============================================
    // Спільний перетин
    // =============================================

    try {

        Interval<int> common =
            arr[0];

        for (int i = 1; i < n; i++) {

            common =
                common.intersection(
                    arr[i]
                );
        }

        cout << "\nСпільний перетин:\n";

        common.print();
    }

    catch (exception& e) {

        cout << "\nПомилка: "
            << e.what()
            << endl;
    }

    return 0;
}