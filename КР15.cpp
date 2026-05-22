#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <windows.h>

using namespace std;

// =====================================================
// 1. КЛАС Rational
// =====================================================

class Rational {

private:

    int numerator;
    int denominator;

    // НСД
    int gcd(int a, int b) {

        while (b != 0) {

            int t = b;
            b = a % b;
            a = t;
        }

        return abs(a);
    }

    // Скорочення дробу
    void reduce() {

        int d = gcd(numerator, denominator);

        numerator /= d;
        denominator /= d;

        if (denominator < 0) {

            numerator *= -1;
            denominator *= -1;
        }
    }

public:

    // Конструктор
    Rational(int n = 0, int d = 1) {

        numerator = n;

        if (d == 0)
            throw invalid_argument(
                "Знаменник не може бути нулем!");

        denominator = d;

        reduce();
    }

    // Setter
    void setDenominator(int d) {

        if (d == 0)
            throw invalid_argument(
                "Знаменник не може бути нулем!");

        denominator = d;

        reduce();
    }

    // Введення
    friend istream& operator>>(
        istream& in,
        Rational& r);

    // Виведення
    friend ostream& operator<<(
        ostream& out,
        const Rational& r);

    // Додавання
    Rational operator+(
        const Rational& r) const {

        return Rational(
            numerator * r.denominator +
            r.numerator * denominator,

            denominator * r.denominator
        );
    }

    // Віднімання
    Rational operator-(
        const Rational& r) const {

        return Rational(
            numerator * r.denominator -
            r.numerator * denominator,

            denominator * r.denominator
        );
    }

    // Унарний мінус
    Rational operator-() const {

        return Rational(
            -numerator,
            denominator
        );
    }

    // Множення
    Rational operator*(
        const Rational& r) const {

        return Rational(
            numerator * r.numerator,
            denominator * r.denominator
        );
    }

    // Ділення
    Rational operator/(
        const Rational& r) const {

        if (r.numerator == 0)
            throw invalid_argument(
                "Ділення на нуль!");

        return Rational(
            numerator * r.denominator,
            denominator * r.numerator
        );
    }

    // Запис у файл
    friend void saveToFile(
        const Rational& r,
        const string& fileName);
};

// operator >>
istream& operator>>(
    istream& in,
    Rational& r) {

    cout << "Чисельник: ";
    in >> r.numerator;

    cout << "Знаменник: ";
    in >> r.denominator;

    if (r.denominator == 0)
        throw invalid_argument(
            "Знаменник не може бути нулем!");

    r.reduce();

    return in;
}

// operator <<
ostream& operator<<(
    ostream& out,
    const Rational& r) {

    out << r.numerator
        << "/"
        << r.denominator;

    return out;
}

// Запис у файл
void saveToFile(
    const Rational& r,
    const string& fileName) {

    ofstream fout(fileName);

    if (!fout)
        throw runtime_error(
            "Помилка відкриття файлу!");

    fout << r;

    fout.close();
}

// =====================================================
// 2. КЛАСИ ЛЮДИНА
// =====================================================

class Human {

protected:

    string pib;
    string gender;
    int age;

public:

    Human(
        string p = "",
        string g = "",
        int a = 0) {

        pib = p;
        gender = g;
        age = a;
    }

    virtual void input() {

        cout << "ПІБ: ";
        cin.ignore();
        getline(cin, pib);

        cout << "Стать: ";
        getline(cin, gender);

        cout << "Вік: ";
        cin >> age;

        if (age < 0)
            throw invalid_argument(
                "Некоректний вік!");
    }

    virtual void show() {

        cout << "ПІБ: "
            << pib
            << endl;

        cout << "Стать: "
            << gender
            << endl;

        cout << "Вік: "
            << age
            << endl;
    }

    virtual string getUniversity() {

        return "Немає";
    }

    virtual ~Human() {}
};

// =====================================================
// Student
// =====================================================

class Student :
    virtual public Human {

protected:

    int course;
    string group;
    string university;

public:

    Student(
        string p = "",
        string g = "",
        int a = 0,
        int c = 1,
        string gr = "",
        string u = "")

        : Human(p, g, a) {

        course = c;
        group = gr;
        university = u;
    }

    void input() override {

        Human::input();

        cout << "Курс: ";
        cin >> course;

        cin.ignore();

        cout << "Група: ";
        getline(cin, group);

        cout << "ВУЗ: ";
        getline(cin, university);
    }

    void show() override {

        Human::show();

        cout << "Курс: "
            << course
            << endl;

        cout << "Група: "
            << group
            << endl;

        cout << "ВУЗ: "
            << university
            << endl;
    }

    string getUniversity() override {

        return university;
    }
};

// =====================================================
// Teacher
// =====================================================

class Teacher :
    virtual public Human {

protected:

    string university;
    string position;
    double salary;

public:

    Teacher(
        string p = "",
        string g = "",
        int a = 0,
        string u = "",
        string pos = "",
        double s = 0)

        : Human(p, g, a) {

        university = u;
        position = pos;
        salary = s;
    }

    void input() override {

        Human::input();

        cin.ignore();

        cout << "ВУЗ: ";
        getline(cin, university);

        cout << "Посада: ";
        getline(cin, position);

        cout << "Зарплата: ";
        cin >> salary;
    }

    void show() override {

        Human::show();

        cout << "ВУЗ: "
            << university
            << endl;

        cout << "Посада: "
            << position
            << endl;

        cout << "Зарплата: "
            << salary
            << endl;
    }

    string getUniversity() override {

        return university;
    }
};

// =====================================================
// Aspirant
// =====================================================

class Aspirant :
    public Student,
    public Teacher {

private:

    string topic;

public:

    Aspirant() {}

    void input() override {

        Human::input();

        cout << "Курс: ";
        cin >> course;

        cin.ignore();

        cout << "Група: ";
        getline(cin, group);

        cout << "ВУЗ: ";
        getline(cin, Student::university);

        Teacher::university =
            Student::university;

        cout << "Посада: ";
        getline(cin, position);

        cout << "Зарплата: ";
        cin >> salary;

        cin.ignore();

        cout << "Тема роботи: ";
        getline(cin, topic);
    }

    void show() override {

        Human::show();

        cout << "Курс: "
            << course
            << endl;

        cout << "Група: "
            << group
            << endl;

        cout << "ВУЗ: "
            << Student::university
            << endl;

        cout << "Посада: "
            << position
            << endl;

        cout << "Зарплата: "
            << salary
            << endl;

        cout << "Тема: "
            << topic
            << endl;
    }

    string getUniversity() override {

        return Student::university;
    }
};

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // ---------- Rational ----------

    try {

        Rational a, b;

        cout << "Перший дріб:\n";
        cin >> a;

        cout << "\nДругий дріб:\n";
        cin >> b;

        cout << "\na = "
            << a
            << endl;

        cout << "b = "
            << b
            << endl;

        cout << "\na + b = "
            << a + b
            << endl;

        cout << "a - b = "
            << a - b
            << endl;

        cout << "a * b = "
            << a * b
            << endl;

        cout << "a / b = "
            << a / b
            << endl;

        saveToFile(a, "rational.txt");

        cout << "\nДріб записано у файл."
            << endl;
    }
    catch (exception& e) {

        cout << "\nПомилка: "
            << e.what()
            << endl;
    }

    // ---------- Human array ----------

    vector<Human*> people;

    int n;

    cout << "\nКількість людей: ";
    cin >> n;

    for (int i = 0; i < n; i++) {

        int type;

        cout << "\n1-Student "
            << "2-Teacher "
            << "3-Aspirant\n";

        cout << "Тип: ";
        cin >> type;

        Human* h = nullptr;

        try {

            if (type == 1)
                h = new Student;

            else if (type == 2)
                h = new Teacher;

            else if (type == 3)
                h = new Aspirant;

            else
                throw invalid_argument(
                    "Невідомий тип!");

            h->input();

            people.push_back(h);
        }
        catch (exception& e) {

            cout << "Помилка: "
                << e.what()
                << endl;

            delete h;
        }
    }

    // Виведення
    cout << "\n===== СПИСОК =====\n";

    for (int i = 0;
        i < people.size();
        i++) {

        people[i]->show();

        cout << "ВУЗ: "
            << people[i]->getUniversity()
            << endl;

        cout << "------------------\n";
    }

    // Очистка пам'яті
    for (int i = 0;
        i < people.size();
        i++) {

        delete people[i];
    }

    return 0;
}