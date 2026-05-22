#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

// Структура "Сфера"
struct Sphere {

    double x;
    double y;
    double z;

    double r;
};

// Введення сфери
void inputSphere(struct Sphere* s) {

    printf("Введіть координати центра:\n");

    printf("x = ");
    scanf("%lf", &s->x);

    printf("y = ");
    scanf("%lf", &s->y);

    printf("z = ");
    scanf("%lf", &s->z);

    printf("Введіть радіус r = ");
    scanf("%lf", &s->r);
}

// Виведення сфери
void printSphere(struct Sphere s) {

    printf("\nСфера:\n");

    printf("Центр: (%.2lf, %.2lf, %.2lf)\n",
        s.x, s.y, s.z);

    printf("Радіус: %.2lf\n", s.r);
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    struct Sphere s;

    inputSphere(&s);

    printSphere(s);

    return 0;
}