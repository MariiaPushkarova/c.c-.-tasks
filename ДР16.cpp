#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <windows.h>

using namespace std;

// =====================================================
// Шаблонний клас Array
// =====================================================

template <typename T>

class Array {

private:

    int size;

    T* data;

public:

    // Конструктор
    Array(int s = 0) {

        size = s;

        data = new T[size];
    }

    // Деструктор
    ~Array() {

        delete[] data;
    }

    // Введення
    void input() {

        for (int i = 0; i < size; i++) {

            cout << "data[" << i << "] = ";

            cin >> data[i];
        }
    }

    // Виведення
    void print() {

        for (int i = 0; i < size; i++) {

            cout << data[i] << " ";
        }

        cout << endl;
    }

    // =================================================
    // Сортування методом хешування
    // =================================================

    void hashSort() {

        hashSortStatic(data, size);
    }

    // =================================================
    // STATIC inplace hash sort
    // =================================================

    static void hashSortStatic(
        T arr[],
        int n) {

        if (n <= 1)
            return;

        // Знаходимо min і max
        T min = arr[0];
        T max = arr[0];

        for (int i = 1; i < n; i++) {

            if (arr[i] < min)
                min = arr[i];

            if (arr[i] > max)
                max = arr[i];
        }

        // Розмір хеш-масиву
        int range =
            max - min + 1;

        int* hash =
            new int[range];

        // Обнулення
        for (int i = 0; i < range; i++) {

            hash[i] = 0;
        }

        // Підрахунок
        for (int i = 0; i < n; i++) {

            hash[arr[i] - min]++;
        }

        // Відновлення масиву
        int index = 0;

        for (int i = 0; i < range; i++) {

            while (hash[i] > 0) {

                arr[index] =
                    i + min;

                index++;

                hash[i]--;
            }
        }

        delete[] hash;
    }
};

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n;

    cout << "Розмір масиву: ";
    cin >> n;

    Array<int> arr(n);

    cout << "\nВведіть елементи:\n";

    arr.input();

    cout << "\nМасив до сортування:\n";

    arr.print();

    // Сортування
    arr.hashSort();

    cout << "\nМасив після hash sort:\n";

    arr.print();

    // =============================================
    // Перевірка static методу
    // =============================================

    int a[6] = { 7, 2, 9, 1, 5, 3 };

    cout << "\nStatic sort:\n";

    Array<int>::hashSortStatic(a, 6);

    for (int i = 0; i < 6; i++) {

        cout << a[i] << " ";
    }

    cout << endl;

    return 0;
}