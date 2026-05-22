#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <list>
#include <cmath>
#include <algorithm>
#include <windows.h>

using namespace std;

// =====================================================
// Rational
// =====================================================

class Rational {

private:

    int num;
    int den;

    int gcd(int a, int b) {

        while (b != 0) {

            int t = b;
            b = a % b;
            a = t;
        }

        return abs(a);
    }

    void reduce() {

        int d = gcd(num, den);

        num /= d;
        den /= d;
    }

public:

    Rational(int n = 0, int d = 1) {

        num = n;
        den = d;

        reduce();
    }

    Rational operator+(
        const Rational& r) const {

        return Rational(
            num * r.den +
            r.num * den,

            den * r.den
        );
    }

    Rational operator*(
        const Rational& r) const {

        return Rational(
            num * r.num,
            den * r.den
        );
    }

    bool operator<(const Rational& r) const {

        return
            (double)num / den
            <
            (double)r.num / r.den;
    }

    friend ostream& operator<<(
        ostream& out,
        const Rational& r) {

        out << r.num
            << "/"
            << r.den;

        return out;
    }

    friend istream& operator>>(
        istream& in,
        Rational& r) {

        cout << "Чисельник: ";
        in >> r.num;

        cout << "Знаменник: ";
        in >> r.den;

        r.reduce();

        return in;
    }

    operator double() const {

        return (double)num / den;
    }
};

// =====================================================
// 1. Черга покупців
// =====================================================

void queueTask() {

    int n;

    cout << "\nКількість покупців: ";
    cin >> n;

    vector<double> t(n);
    vector<double> c(n);

    cout << "Час обслуговування:\n";

    for (int i = 0; i < n; i++) {

        cin >> t[i];
    }

    double finish = 0;

    for (int i = 0; i < n; i++) {

        double arrival = i;

        if (finish < arrival)
            finish = arrival;

        finish += t[i];

        c[i] = finish - arrival;
    }

    cout << "\nЧас перебування в черзі:\n";

    for (int i = 0; i < n; i++) {

        cout << "c[" << i + 1
            << "] = "
            << c[i]
            << endl;
    }

    int minIndex = 0;
    int maxIndex = 0;

    for (int i = 1; i < n; i++) {

        if (t[i] < t[minIndex])
            minIndex = i;

        if (c[i] > c[maxIndex])
            maxIndex = i;
    }

    cout << "\nНайменший час обслуговування: покупець "
        << minIndex + 1
        << endl;

    cout << "Найдовше був у черзі: покупець "
        << maxIndex + 1
        << endl;
}

// =====================================================
// 2. d-вимірні вектори
// =====================================================

double vectorNorm(
    const vector<double>& v) {

    double sum = 0;

    for (int i = 0; i < v.size(); i++) {

        sum += v[i] * v[i];
    }

    return sqrt(sum);
}

void vectorsTask() {

    int n, d;

    cout << "\nКількість векторів: ";
    cin >> n;

    cout << "Розмірність d: ";
    cin >> d;

    vector< vector<double> > vectors(
        n,
        vector<double>(d)
    );

    for (int i = 0; i < n; i++) {

        cout << "\nВектор "
            << i + 1
            << ":\n";

        for (int j = 0; j < d; j++) {

            cin >> vectors[i][j];
        }
    }

    double totalNorm = 0;

    for (int i = 0; i < n; i++) {

        totalNorm +=
            vectorNorm(vectors[i]);
    }

    cout << "\nСума норм = "
        << totalNorm
        << endl;
}

// =====================================================
// 3. Шаблон Polynomial
// =====================================================

template <typename T>

class Polynomial {

private:

    list<T> coef;

public:

    void input(int n) {

        T x;

        for (int i = 0; i < n; i++) {

            cin >> x;

            coef.push_back(x);
        }
    }

    void print() {

        int power =
            coef.size() - 1;

        for (auto x : coef) {

            cout << x;

            if (power > 0)
                cout << "x^"
                << power
                << " + ";

            power--;
        }

        cout << endl;
    }

    // Додавання
    Polynomial<T> operator+(
        const Polynomial<T>& p) {

        Polynomial<T> res;

        auto it1 = coef.begin();
        auto it2 = p.coef.begin();

        while (
            it1 != coef.end() ||
            it2 != p.coef.end()
            ) {

            T a = 0;
            T b = 0;

            if (it1 != coef.end()) {

                a = *it1;
                ++it1;
            }

            if (it2 != p.coef.end()) {

                b = *it2;
                ++it2;
            }

            res.coef.push_back(a + b);
        }

        return res;
    }

    // Значення полінома
    double value(double x) {

        double res = 0;

        for (auto c : coef) {

            res = res * x + (double)c;
        }

        return res;
    }
};

void polynomialTask() {

    Polynomial<int> p1;

    int n;

    cout << "\nКількість коефіцієнтів int: ";
    cin >> n;

    cout << "Введіть коефіцієнти:\n";

    p1.input(n);

    cout << "\nПоліном:\n";

    p1.print();

    cout << "P(2) = "
        << p1.value(2)
        << endl;

    // Rational
    Polynomial<Rational> pr;

    cout << "\nКількість Rational коефіцієнтів: ";
    cin >> n;

    cout << "Введіть Rational коефіцієнти:\n";

    pr.input(n);

    cout << "\nПоліном Rational:\n";

    pr.print();
}

// =====================================================
// 4. Матриця як vector<list>
// =====================================================

void matrixTask() {

    int n, m;

    cout << "\nn = ";
    cin >> n;

    cout << "m = ";
    cin >> m;

    vector< list<int> > matrix(n);

    cout << "\nВведіть матрицю:\n";

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < m; j++) {

            int x;

            cin >> x;

            matrix[i].push_back(x);
        }
    }

    // Сортування рядків
    sort(
        matrix.begin(),
        matrix.end(),

        [](list<int>& a,
            list<int>& b) {

                int maxA =
                    *max_element(
                        a.begin(),
                        a.end()
                    );

                int maxB =
                    *max_element(
                        b.begin(),
                        b.end()
                    );

                return maxA > maxB;
        }
    );

    cout << "\nМатриця після сортування:\n";

    for (auto row : matrix) {

        for (auto x : row) {

            cout << x << " ";
        }

        cout << endl;
    }
}

// =====================================================
// MAIN MENU
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int choice;

    do {

        cout << "\n=========== MENU ===========\n";

        cout << "1 - Черга покупців\n";
        cout << "2 - d-вимірні вектори\n";
        cout << "3 - Поліном\n";
        cout << "4 - Матриця\n";
        cout << "0 - Вихід\n";

        cout << "\nВаш вибір: ";

        cin >> choice;

        switch (choice) {

        case 1:

            queueTask();
            break;

        case 2:

            vectorsTask();
            break;

        case 3:

            polynomialTask();
            break;

        case 4:

            matrixTask();
            break;
        }

    } while (choice != 0);

    return 0;
}