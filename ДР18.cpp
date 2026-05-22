#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, m;

    vector<string> V1;
    vector<string> V2;
    vector<string> result;

    cout << "Кількість рядків у V1: ";
    cin >> n;

    cout << "Введіть V1:\n";
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        V1.push_back(s);
    }

    cout << "Кількість рядків у V2: ";
    cin >> m;

    cout << "Введіть V2:\n";
    for (int i = 0; i < m; i++) {
        string s;
        cin >> s;
        V2.push_back(s);
    }

    sort(V1.begin(), V1.end(), greater<string>());
    sort(V2.begin(), V2.end(), greater<string>());

    set_union(
        V1.begin(), V1.end(),
        V2.begin(), V2.end(),
        back_inserter(result),
        greater<string>()
    );

    cout << "\nРезультат у порядку незростання:\n";

    for (string s : result) {
        cout << s << " ";
    }

    return 0;
}