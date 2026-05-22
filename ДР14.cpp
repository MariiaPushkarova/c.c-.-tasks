#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cmath>
#include <windows.h>

using namespace std;

const double PI = 3.141592653589793;

// =====================================================
// Клас Point
// =====================================================

class Point {

public:

    double x;
    double y;

    Point(double x = 0, double y = 0) {

        this->x = x;
        this->y = y;
    }

    // Переміщення
    void move(double dx, double dy) {

        x += dx;
        y += dy;
    }

    // Поворот навколо початку координат
    void rotate(double angle) {

        double rad =
            angle * PI / 180.0;

        double nx =
            x * cos(rad) -
            y * sin(rad);

        double ny =
            x * sin(rad) +
            y * cos(rad);

        x = nx;
        y = ny;
    }

    void print() {

        cout << "("
            << x
            << ", "
            << y
            << ")";
    }
};

// =====================================================
// Базовий клас Figure
// =====================================================

class Figure {

public:

    virtual double area() = 0;

    virtual double perimeter() = 0;

    virtual void move(
        double dx,
        double dy) = 0;

    virtual void rotate(
        double angle) = 0;

    virtual void show() = 0;

    virtual ~Figure() {}
};

// =====================================================
// Клас Trapezoid
// =====================================================

class Trapezoid : public Figure {

private:

    Point A, B, C, D;

public:

    Trapezoid(
        Point a,
        Point b,
        Point c,
        Point d) {

        A = a;
        B = b;
        C = c;
        D = d;
    }

    double side(
        Point p1,
        Point p2) {

        return sqrt(
            pow(p1.x - p2.x, 2)
            +
            pow(p1.y - p2.y, 2)
        );
    }

    double perimeter() override {

        return
            side(A, B)
            +
            side(B, C)
            +
            side(C, D)
            +
            side(D, A);
    }

    double area() override {

        double h =
            fabs(A.y - D.y);

        double a =
            side(A, B);

        double b =
            side(C, D);

        return (a + b) * h / 2;
    }

    void move(
        double dx,
        double dy) override {

        A.move(dx, dy);
        B.move(dx, dy);
        C.move(dx, dy);
        D.move(dx, dy);
    }

    void rotate(
        double angle) override {

        A.rotate(angle);
        B.rotate(angle);
        C.rotate(angle);
        D.rotate(angle);
    }

    void show() override {

        cout << "\nТрапеція:\n";

        A.print(); cout << endl;
        B.print(); cout << endl;
        C.print(); cout << endl;
        D.print(); cout << endl;

        cout << "Площа = "
            << area()
            << endl;

        cout << "Периметр = "
            << perimeter()
            << endl;
    }
};

// =====================================================
// Клас Parallelogram
// =====================================================

class Parallelogram : public Figure {

private:

    Point A, B, C, D;

public:

    Parallelogram(
        Point a,
        Point b,
        Point c,
        Point d) {

        A = a;
        B = b;
        C = c;
        D = d;
    }

    double side(
        Point p1,
        Point p2) {

        return sqrt(
            pow(p1.x - p2.x, 2)
            +
            pow(p1.y - p2.y, 2)
        );
    }

    double perimeter() override {

        return
            2 *
            (
                side(A, B)
                +
                side(B, C)
                );
    }

    double area() override {

        double base =
            side(A, B);

        double h =
            fabs(D.y - A.y);

        return base * h;
    }

    void move(
        double dx,
        double dy) override {

        A.move(dx, dy);
        B.move(dx, dy);
        C.move(dx, dy);
        D.move(dx, dy);
    }

    void rotate(
        double angle) override {

        A.rotate(angle);
        B.rotate(angle);
        C.rotate(angle);
        D.rotate(angle);
    }

    void show() override {

        cout << "\nПаралелограм:\n";

        A.print(); cout << endl;
        B.print(); cout << endl;
        C.print(); cout << endl;
        D.print(); cout << endl;

        cout << "Площа = "
            << area()
            << endl;

        cout << "Периметр = "
            << perimeter()
            << endl;
    }
};

// =====================================================
// Клас Circle
// =====================================================

class Circle : public Figure {

private:

    Point center;

    double r;

public:

    Circle(
        Point c,
        double radius) {

        center = c;

        r = radius;
    }

    double area() override {

        return PI * r * r;
    }

    double perimeter() override {

        return 2 * PI * r;
    }

    void move(
        double dx,
        double dy) override {

        center.move(dx, dy);
    }

    void rotate(
        double angle) override {

        center.rotate(angle);
    }

    void show() override {

        cout << "\nКруг:\n";

        cout << "Центр ";

        center.print();

        cout << endl;

        cout << "Радіус = "
            << r
            << endl;

        cout << "Площа = "
            << area()
            << endl;

        cout << "Довжина кола = "
            << perimeter()
            << endl;
    }
};

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    // Трапеція
    Trapezoid t(
        Point(0, 0),
        Point(4, 0),
        Point(3, 2),
        Point(1, 2)
    );

    t.show();

    t.move(2, 1);

    t.rotate(30);

    t.show();

    // Паралелограм
    Parallelogram p(
        Point(0, 0),
        Point(4, 0),
        Point(6, 3),
        Point(2, 3)
    );

    p.show();

    // Круг
    Circle c(
        Point(0, 0),
        5
    );

    c.show();

    return 0;
}