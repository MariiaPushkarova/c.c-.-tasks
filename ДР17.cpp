#include <iostream>
#include <list>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    list<int> numbers;
    int n, x;

    cout << "Введіть кількість елементів: ";
    cin >> n;

    cout << "Введіть елементи списку:\n";
    for (int i = 0; i < n; i++) {
        cin >> x;
        numbers.push_back(x);
    }

    for (auto it = numbers.begin(); it != numbers.end(); ) {

        if (*it != 0) {
            it = numbers.insert(it, -1);
            ++it;
        }

        if (*it == 2) {
            ++it;
            it = numbers.insert(it, 0);
            ++it;
        }
        else {
            ++it;
        }
    }

    cout << "\nРезультат:\n";
    for (int value : numbers) {
        cout << value << " ";
    }

    return 0;
}