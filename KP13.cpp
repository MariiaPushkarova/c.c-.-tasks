
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <string>

using namespace std;

// =====================================================
// 1. КЛАС Rational
// =====================================================

class Rational {

private:

    int nominator;
    unsigned int denominator;

    int gcd(int a, int b) {

        while (b != 0) {

            int t = b;
            b = a % b;
            a = t;
        }

        return abs(a);
    }

    void reduce() {

        int d = gcd(nominator, denominator);

        nominator /= d;
        denominator /= d;
    }

public:

    // Конструктор за замовчуванням
    Rational() {

        nominator = 1;
        denominator = 1;
    }

    // Конструктор з параметрами
    Rational(int n, unsigned int d) {

        nominator = n;

        if (d == 0)
            denominator = 1;
        else
            denominator = d;

        reduce();
    }

    // set методи
    void setNominator(int n) {

        nominator = n;
    }

    void setDenominator(unsigned int d) {

        if (d != 0)
            denominator = d;
    }

    // Введення
    void input() {

        cout << "Чисельник: ";
        cin >> nominator;

        do {
            cout << "Знаменник: ";
            cin >> denominator;

        } while (denominator == 0);

        reduce();
    }

    // Виведення
    void print() const {

        cout << nominator << "/" << denominator;
    }

    // Додавання
    Rational operator+(const Rational& r) const {

        return Rational(
            nominator * r.denominator +
            r.nominator * denominator,

            denominator * r.denominator
        );
    }

    // Множення
    Rational operator*(const Rational& r) const {

        return Rational(
            nominator * r.nominator,
            denominator * r.denominator
        );
    }

    // Порівняння
    bool operator<(const Rational& r) const {

        return
            (double)nominator / denominator
            <
            (double)r.nominator / r.denominator;
    }

    bool operator>(const Rational& r) const {

        return
            (double)nominator / denominator
            >
            (double)r.nominator / r.denominator;
    }

    bool operator==(const Rational& r) const {

        return
            nominator == r.nominator &&
            denominator == r.denominator;
    }

    double toDouble() const {

        return (double)nominator / denominator;
    }
};

// Пошук мінімального дробу
void findMinRational() {

    int n;

    cout << "\nКількість дробів: ";
    cin >> n;

    vector<Rational> arr(n);

    for (int i = 0; i < n; i++) {

        cout << "\nДріб " << i + 1 << endl;

        arr[i].input();
    }

    Rational min = arr[0];

    for (int i = 1; i < n; i++) {

        if (arr[i] < min)
            min = arr[i];
    }

    cout << "\nМінальний дріб: ";
    min.print();
    cout << endl;
}

// Сума ряду
void seriesSum() {

    double sum = 0;
    double eps = 0.01;

    int n = 1;
    int sign = 1;

    while (true) {

        double term = sign * 1.0 / (n * n);

        if (fabs(term) < eps)
            break;

        sum += term;

        sign *= -1;
        n++;
    }

    cout << "\nСума ряду = " << sum << endl;

    cout << "pi^2 / 12 = "
         << M_PI * M_PI / 12
         << endl;
}

// =====================================================
// 2. КЛАС Point
// =====================================================

class Point {

private:

    double x;
    double y;

    static int count;

public:

    Point(double x = 0, double y = 0) {

        this->x = x;
        this->y = y;

        count++;
    }

    double getX() const {

        return x;
    }

    double getY() const {

        return y;
    }

    static int counter() {

        return count;
    }
};

int Point::count = 0;

// Відстань між точками

double distance(Point a, Point b) {

    return sqrt(
        pow(a.getX() - b.getX(), 2)
        +
        pow(a.getY() - b.getY(), 2)
    );
}

void polygonTask() {

    vector<Point> poly;

    char ans;

    do {

        double x, y;

        cout << "\nВведіть x: ";
        cin >> x;

        cout << "Введіть y: ";
        cin >> y;

        poly.push_back(Point(x, y));

        cout << "Ввести вершину? (y/n): ";
        cin >> ans;

    } while (ans == 'y' || ans == 'Y');

    double perimeter = 0;

    for (int i = 0; i < poly.size(); i++) {

        perimeter +=
            distance(
                poly[i],
                poly[(i + 1) % poly.size()]
            );
    }

    cout << "\nКількість вершин = "
         << Point::counter()
         << endl;

    cout << "Периметр = "
         << perimeter
         << endl;
}

// =====================================================
// 3. КЛАС Polynomial
// =====================================================

class Polynomial {

private:

    int N;

    double* coef;

public:

    // Конструктор
    Polynomial(int n = 0) {

        N = n;

        coef = new double[N];

        for (int i = 0; i < N; i++)
            coef[i] = 0;
    }

    // Копі-конструктор
    Polynomial(const Polynomial& p) {

        N = p.N;

        coef = new double[N];

        for (int i = 0; i < N; i++)
            coef[i] = p.coef[i];
    }

    // Деструктор
    ~Polynomial() {

        delete[] coef;
    }

    // Оператор присвоєння
    Polynomial& operator=(const Polynomial& p) {

        if (this != &p) {

            delete[] coef;

            N = p.N;

            coef = new double[N];

            for (int i = 0; i < N; i++)
                coef[i] = p.coef[i];
        }

        return *this;
    }

    // Заповнення
    void input() {

        for (int i = 0; i < N; i++) {

            cout << "coef[" << i << "] = ";
            cin >> coef[i];
        }
    }

    // Зміна коефіцієнта
    void setCoef(int index, double value) {

        if (index >= 0 && index < N)
            coef[index] = value;
    }

    // Виведення
    void print() const {

        for (int i = N - 1; i >= 0; i--) {

            cout << coef[i];

            if (i > 0)
                cout << "x^" << i << " + ";
        }

        cout << endl;
    }

    // Запис у файл
    friend void saveBinary(
        const Polynomial& p,
        const string& fileName);

    // Зчитування з файлу
    friend void loadBinary(
        Polynomial& p,
        const string& fileName);
};

void saveBinary(
    const Polynomial& p,
    const string& fileName) {

    ofstream fout(fileName,
                  ios::binary);

    fout.write((char*)&p.N,
               sizeof(int));

    fout.write((char*)p.coef,
               sizeof(double) * p.N);

    fout.close();
}

void loadBinary(
    Polynomial& p,
    const string& fileName) {

    ifstream fin(fileName,
                 ios::binary);

    fin.read((char*)&p.N,
             sizeof(int));

    delete[] p.coef;

    p.coef = new double[p.N];

    fin.read((char*)p.coef,
             sizeof(double) * p.N);

    fin.close();
}

// =====================================================
// MAIN
// =====================================================

int main() {

    // ---------- Rational ----------

    findMinRational();

    seriesSum();

    // ---------- Point ----------

    polygonTask();

    // ---------- Polynomial ----------

    int n;

    cout << "\nКількість коефіцієнтів полінома: ";
    cin >> n;

    Polynomial p(n);

    p.input();

    cout << "\nПоліном:\n";
    p.print();

    saveBinary(p, "poly.dat");

    Polynomial p2;

    loadBinary(p2, "poly.dat");

    cout << "\nПоліном з файлу:\n";
    p2.print();

    return 0;
}
```
